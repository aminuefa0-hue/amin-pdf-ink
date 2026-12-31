/* Copyright 2026 the SumatraPDF project authors (see AUTHORS file).
   License: GPLv3 */

#include "base/Base.h"
#include "base/GuessFileType.h"
#include "gui/Dpi.h"
#include "gui/UIModels.h"
#include "Settings.h"
#include "AppSettings.h"
#include "Annotation.h"
#include "DocController.h"
#include "EngineBase.h"
#include "EngineAll.h"
#include "DisplayModel.h"
#include "RenderCache.h"
#include "Theme.h"
#include "TextSelection.h"
#include "AIChatTypes.h"
#include "WindowTab.h"
#include "SumatraPDF.h"
#include "AnnotEditToolbar.h"
#include "Notifications.h"
#include "MainWindow.h"
#include "Selection.h"
#include "SelectTextKeyboard.h"
#include "Commands.h"
#include "Toolbar.h"
#include "Translations.h"
#include "AnnotPlacement.h"
#include "AnnotPlacementCommon.h"
#include "InkShapes.h"

Kind kNotifPointAnnotationPlacement = "notifTextAnnotationPlacement";

Kind kNotifLineAnnotationPlacement = "notifLineAnnotationPlacement";

Kind kNotifPolyLineAnnotationPlacement = "notifPolyLineAnnotationPlacement";

Kind kNotifShapeAnnotationPlacement = "notifShapeAnnotationPlacement";

Kind kNotifInkAnnotationPlacement = "notifInkAnnotationPlacement";

Kind kNotifHighlighterPlacement = "notifHighlighterPlacement";

Kind kNotifEraserPlacement = "notifEraserPlacement";

// The same values the create path will use, so the preview shows what the
// click creates.
void FreeTextPlacementArgs(int cmdId, AnnotCreateArgs& args) {
    args.annotType = AnnotationType::FreeText;
    SetAnnotCreateArgs(args, FindCustomCommand(cmdId));
}

int FreeTextFontSize(const AnnotCreateArgs& args) {
    return args.textSize > 0 ? args.textSize : 12;
}

float FreeTextPadding(const AnnotCreateArgs& args) {
    return FreeTextPadding(args.borderWidth);
}

float FreeTextPadding(int borderWidth) {
    return 2.f * (float)std::max(borderWidth, 0);
}

float FreeTextWrappedHeight(int lines, int fontSize, int borderWidth) {
    return (float)lines * (float)fontSize * kFreeTextLineHeight + 2.f * FreeTextPadding(borderWidth);
}

Str FreeTextPlacementContent(const AnnotCreateArgs& args) {
    if (str::IsEmptyOrWhiteSpace(args.content)) {
        return StrL(kDefaultFreeTextContent);
    }
    return args.content;
}

void AnnotPlacement::Reset() {
    kind = AnnotPlacementKind::None;
    cmdId = 0;
    pageNo = -1;
    pos = {};
    start = {};
    end = {};
    rect = {};
    VecClear(points);
    VecClear(strokeCounts);
    inkGroupId = 0;
    inkReleasedAt = 0;
    circle = false;
    mouseDown = false;
    didDrag = false;
    constrain = false;
    erasing = false;
    inkHoldAnchor = {};
    inkHoldMs = 0;
    inkShape = 0;
    VecClear(inkShapePoints);
    inkShiftLine = false;
}

AnnotPlacementKind KindOf(MainWindow* win) {
    return win ? win->annotPlacement.kind : AnnotPlacementKind::None;
}

Kind NotifGroupForKind(AnnotPlacementKind kind) {
    switch (kind) {
        case AnnotPlacementKind::Text:
        case AnnotPlacementKind::FreeText:
        case AnnotPlacementKind::Stamp:
        case AnnotPlacementKind::Caret:
        case AnnotPlacementKind::FileAttachment:
            return kNotifPointAnnotationPlacement;
        case AnnotPlacementKind::Line:
            return kNotifLineAnnotationPlacement;
        case AnnotPlacementKind::PolyLine:
            return kNotifPolyLineAnnotationPlacement;
        case AnnotPlacementKind::Shape:
            return kNotifShapeAnnotationPlacement;
        case AnnotPlacementKind::Ink:
            return kNotifInkAnnotationPlacement;
        case AnnotPlacementKind::Highlighter:
            return kNotifHighlighterPlacement;
        case AnnotPlacementKind::Eraser:
            return kNotifEraserPlacement;
        default:
            return nullptr;
    }
}

int OrigCommandId(int cmdId) {
    CustomCommand* cmd = FindCustomCommand(cmdId);
    return cmd ? cmd->origId : cmdId;
}

AnnotPlacementKind PlacementKindFromCommand(int cmdId) {
    switch (OrigCommandId(cmdId)) {
        case CmdCreateAnnotText:
            return AnnotPlacementKind::Text;
        case CmdCreateAnnotFreeText:
            return AnnotPlacementKind::FreeText;
        case CmdCreateAnnotStamp:
            return AnnotPlacementKind::Stamp;
        case CmdCreateAnnotCaret:
            return AnnotPlacementKind::Caret;
        case CmdCreateAnnotFileAttachment:
            return AnnotPlacementKind::FileAttachment;
        case CmdCreateAnnotLine:
            return AnnotPlacementKind::Line;
        case CmdCreateAnnotPolyLine:
            return AnnotPlacementKind::PolyLine;
        case CmdCreateAnnotSquare:
        case CmdCreateAnnotCircle:
        case CmdCreateAnnotRedact:
            return AnnotPlacementKind::Shape;
        case CmdInkHighlighter:
        case CmdCreateAnnotInk:
            return AnnotPlacementKind::Ink;
        case CmdAnnotationHighlightBrush:
            return AnnotPlacementKind::Highlighter;
        case CmdInkEraser:
            return AnnotPlacementKind::Eraser;
        default:
            return AnnotPlacementKind::None;
    }
}

bool CommandUsesPlacementMode(int cmdId) {
    return PlacementKindFromCommand(cmdId) != AnnotPlacementKind::None;
}

bool IsPlacingAnnotation(MainWindow* win) {
    return KindOf(win) != AnnotPlacementKind::None;
}

bool IsPointPlacementKind(AnnotPlacementKind kind) {
    return kind == AnnotPlacementKind::Text || kind == AnnotPlacementKind::FreeText ||
           kind == AnnotPlacementKind::Stamp || kind == AnnotPlacementKind::Caret ||
           kind == AnnotPlacementKind::FileAttachment;
}

bool IsPlacingPointAnnotation(MainWindow* win) {
    return IsPointPlacementKind(KindOf(win));
}

bool IsPlacingLineAnnotation(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::Line;
}

bool IsPlacingPolyLineAnnotation(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::PolyLine;
}

bool IsPlacingShapeAnnotation(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::Shape;
}

bool IsPlacingInkAnnotation(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::Ink;
}

bool IsPlacingHighlighterAnnotation(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::Highlighter;
}

bool IsPlacingEraser(MainWindow* win) {
    return KindOf(win) == AnnotPlacementKind::Eraser;
}

bool PlacementPenDraws(MainWindow* win) {
    return IsPlacingInkAnnotation(win) || IsPlacingEraser(win);
}

bool HasPreview(AnnotPlacementKind kind) {
    return kind == AnnotPlacementKind::FreeText || kind == AnnotPlacementKind::Stamp ||
           kind == AnnotPlacementKind::Caret || kind == AnnotPlacementKind::FileAttachment ||
           kind == AnnotPlacementKind::Line || kind == AnnotPlacementKind::PolyLine ||
           kind == AnnotPlacementKind::Shape || kind == AnnotPlacementKind::Ink;
}

Str PlacementNotification(AnnotPlacementKind kind, bool circle, int cmdId) {
    if (OrigCommandId(cmdId) == CmdCreateAnnotRedact) {
        return Tr("Mark content for redaction. Drag or click twice. **Esc** to cancel.");
    }
    switch (kind) {
        case AnnotPlacementKind::Stamp:
            return Tr("Place stamp annotation. **Esc** to cancel.");
        case AnnotPlacementKind::Caret:
            return Tr("Place caret annotation. **Esc** to cancel.");
        case AnnotPlacementKind::FileAttachment:
            return Tr("Place file attachment. **Esc** to cancel.");
        case AnnotPlacementKind::Text:
            return Tr("Place text annotation. **Esc** to cancel.");
        case AnnotPlacementKind::FreeText:
            return Tr("Place free text annotation. **Esc** to cancel.");
        case AnnotPlacementKind::Line:
            return Tr("Place line annotation. **Shift** to snap to multiples of 45 degrees. **Esc** to cancel.");
        case AnnotPlacementKind::PolyLine:
            return Tr(
                "Place polyline annotation. **Double-click**, **right-click**, **Space**, or **Enter** to finish, "
                "**Ctrl+click** to close it. **Shift** to snap to multiples of 45 degrees. **Esc** to cancel.");
        case AnnotPlacementKind::Shape:
            return circle
                       ? Tr("Place circle annotation. Drag or click twice. **Shift** for a circle. **Esc** to cancel.")
                       : Tr("Place rectangle annotation. Drag or click twice. **Shift** for a square. **Esc** to "
                            "cancel.");
        case AnnotPlacementKind::Ink:
            return Tr("Draw ink annotation. Release to finish. **Esc** to cancel.");
        case AnnotPlacementKind::Highlighter:
            return Tr("Select text to highlight it. **Esc** or **Enter** to finish.");
        case AnnotPlacementKind::Eraser:
            return Tr("Drag over ink strokes to erase them. **Esc** to finish.");
        default:
            return {};
    }
}

bool FinishPolyLineAnnotationPlacement(MainWindow* win) {
    if (!IsPlacingPolyLineAnnotation(win)) {
        return false;
    }
    return FinishAnnotationPlacement(win);
}

bool FinishInkAnnotationPlacement(MainWindow* win) {
    if (!IsPlacingInkAnnotation(win)) {
        return false;
    }
    return FinishAnnotationPlacement(win);
}

void EndCurrentPlacement(MainWindow* win) {
    if (IsPlacingInkAnnotation(win)) {
        FinishInkAnnotationPlacement(win);
        return;
    }
    CancelAnnotationPlacement(win);
}

Point ShapePlacementEnd(const AnnotPlacement& p, DisplayModel* dm) {
    Point start = dm->CvtToScreen(p.pageNo, p.start);
    Point end = p.end;
    if (!p.constrain) {
        return end;
    }
    int dx = end.x - start.x;
    int dy = end.y - start.y;
    int size = std::max(abs(dx), abs(dy));
    end.x = start.x + (dx < 0 ? -size : size);
    end.y = start.y + (dy < 0 ? -size : size);
    return end;
}

Rect ShapePlacementScreenRect(const AnnotPlacement& p, DisplayModel* dm) {
    Point start = dm->CvtToScreen(p.pageNo, p.start);
    Point end = ShapePlacementEnd(p, dm);
    return Rect::FromXY(start, end);
}

// Keep the cursor at the requested point while constraining only the line end.
Point SnapLineEndpoint(Point start, Point end) {
    int dx = end.x - start.x;
    int dy = end.y - start.y;
    if (dx == 0 && dy == 0) {
        return end;
    }

    constexpr float kSnapAngle = 0.785398163f; // pi / 4
    float angle = atan2f((float)dy, (float)dx);
    float distance = sqrtf((float)(dx * dx) + (float)(dy * dy));
    float snappedAngle = roundf(angle / kSnapAngle) * kSnapAngle;
    return {start.x + (int)roundf(distance * cosf(snappedAngle)), start.y + (int)roundf(distance * sinf(snappedAngle))};
}

// How many screen pixels one PDF point of the page covers at the current zoom.
//
// This is the same factor the page bitmap (and so the committed ink annotation
// drawn into it) is rendered at: DisplayModel::GetZoomReal(). Measuring it with
// CvtToScreen over a 1-pt step was the "word gets bigger when the pen lifts"
// bug: CvtToScreen returns whole pixels, so a 1-pt step gives
// round(zoom) - 1 px at 1.4 px/pt - and the live pen preview was drawn ~30%
// thinner than the stroke MuPDF rendered on pen-up.
float PxPerPagePt(DisplayModel* dm, int pageNo) {
    if (!dm) {
        return 1.f;
    }
    float zoom = 0.f;
    if (PageInfo* pi = dm->GetPageInfo(pageNo)) {
        zoom = pi->zoomReal;
    }
    if (!(zoom > 0.01f)) {
        zoom = dm->GetZoomReal(pageNo);
    }
    if (zoom > 0.01f) {
        return zoom;
    }
    // no layout zoom yet: measure a long page-space span on both axes, so the
    // whole-pixel rounding of CvtToScreen is at most 0.005 px/pt, whatever the
    // page rotation (0/90/180/270) is
    constexpr float kSpan = 100.f;
    Point p0 = dm->CvtToScreen(pageNo, PointF(0, 0));
    Point p1 = dm->CvtToScreen(pageNo, PointF(kSpan, 0));
    Point p2 = dm->CvtToScreen(pageNo, PointF(0, kSpan));
    float ax = (float)(p1.x - p0.x), ay = (float)(p1.y - p0.y);
    float bx = (float)(p2.x - p0.x), by = (float)(p2.y - p0.y);
    float px = std::max(hypotf(ax, ay), hypotf(bx, by)) / kSpan;
    return px > 0.01f ? px : 1.f;
}

// Screen rect of a preview box anchored at the cursor. The screen -> page ->
// screen round trip can lose a pixel (both conversions bias by 0.499 and then
// truncate), which shows as a preview sitting a pixel off the mouse, so shift
// the box by however much the round trip drifted.
Rect PlacementPreviewScreenRect(DisplayModel* dm, int pageNo, Point pt, PointF pagePt, RectF pageRect) {
    Rect r = dm->CvtToScreen(pageNo, pageRect);
    if (r.IsEmpty()) {
        return {};
    }
    Point anchor = dm->CvtToScreen(pageNo, pagePt);
    r.Offset(pt.x - anchor.x, pt.y - anchor.y);
    return r;
}

// Where the free text preview box currently is on screen; empty when the
// cursor isn't over a visible page.
Rect FreeTextPlacementScreenRect(MainWindow* win, DisplayModel* dm) {
    AnnotPlacement& p = win->annotPlacement;
    if (!dm || p.rect.dx <= 0 || p.rect.dy <= 0) {
        return {};
    }
    int pageNo = dm->GetPageNoByPoint(p.pos);
    if (!dm->ValidPageNo(pageNo) || !dm->PageVisible(pageNo)) {
        return {};
    }
    PointF pagePt = dm->CvtFromScreen(p.pos, pageNo);
    RectF pageRect = RectPlacedInView(pagePt, p.rect.Size(), dm->PageRotation(pageNo));
    return PlacementPreviewScreenRect(dm, pageNo, p.pos, pagePt, pageRect);
}

// The box and the text of a new free text annotation are upright in the view.
void SetFreeTextBox(AnnotCreateArgs& args, DisplayModel* dm, int pageNo, PointF ptOnPage, SizeF size) {
    args.viewRotation = NormalizeRotation(dm->PageRotation(pageNo));
    args.hasRect = true;
    args.rect = RectPlacedInView(ptOnPage, size, args.viewRotation);
}

// Screen pixels per PDF point, so an edit box matches the rendered text.
float FreeTextScale(DisplayModel* dm, Annotation* annot) {
    int pageNo = PageNo(annot);
    RectF pageRect = GetRect(annot);
    Rect rc = dm->CvtToScreen(pageNo, pageRect);
    bool sideways = NormalizeRotation(dm->PageRotation(pageNo)) % 180 != 0;
    float dy = sideways ? pageRect.dx : pageRect.dy;
    return dy > 0 ? (float)rc.dy / dy : 1.f;
}

// A shape snapped from an ink stroke looks like the stroke it replaces: the
// ink's color and width, not the shape's own defaults
static void SetInkSnapArgs(const AnnotPlacement& p, AnnotCreateArgs& args) {
    if (p.inkShape == 0) {
        return;
    }
    auto& a = gSettings->annotations;
    ParsedColor* col = GetParsedColor(a.inkColor);
    if (col && col->parsedOk) {
        args.col = *col;
    }
    args.borderWidth = a.inkBorderWidth;
}

bool AnnotationPlacementFillCreate(MainWindow* win, AnnotationType type, Point& pt, int& pageNo, PointF& ptOnPage,
                                   PointF& lineEndOnPage, AnnotCreateArgs& args) {
    if (!IsPlacingAnnotation(win)) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    if (!dm) {
        return false;
    }
    switch (p.kind) {
        case AnnotPlacementKind::Ink:
            if (type != AnnotationType::Ink || len(p.points) == 0 || len(p.strokeCounts) == 0) {
                return false;
            }
            pageNo = p.pageNo;
            if (!dm->ValidPageNo(pageNo)) {
                return false;
            }
            ptOnPage = p.points[0];
            pt = dm->CvtToScreen(pageNo, VecLast(p.points));
            args.inkHighlight = OrigCommandId(p.cmdId) == CmdInkHighlighter;
            args.inkGroupId = p.inkGroupId;
            args.inkStrokeCounts = &p.strokeCounts;
            args.inkPoints = &p.points;
            return true;
        case AnnotPlacementKind::Shape: {
            bool validType =
                type == AnnotationType::Square || type == AnnotationType::Circle || type == AnnotationType::Redact;
            if (!validType) {
                return false;
            }
            pageNo = p.pageNo;
            if (!dm->ValidPageNo(pageNo) || p.rect.IsEmpty()) {
                return false;
            }
            ptOnPage = p.rect.TL();
            Rect screenRect = dm->CvtToScreen(pageNo, p.rect);
            pt = screenRect.BR();
            args.hasRect = true;
            args.rect = p.rect;
            SetInkSnapArgs(p, args);
            return true;
        }
        case AnnotPlacementKind::Line:
            if (type != AnnotationType::Line) {
                return false;
            }
            pageNo = p.pageNo;
            if (!dm->ValidPageNo(pageNo)) {
                return false;
            }
            ptOnPage = p.start;
            lineEndOnPage = dm->CvtFromScreen(p.end, pageNo);
            pt = p.end;
            args.hasLineEnd = true;
            args.lineEnd = lineEndOnPage;
            SetInkSnapArgs(p, args);
            return true;
        case AnnotPlacementKind::PolyLine: {
            // a polygon only comes here from a snapped ink stroke
            bool validType = type == AnnotationType::PolyLine || (type == AnnotationType::Polygon && p.inkShape != 0);
            if (!validType || len(p.points) < 2) {
                return false;
            }
            pageNo = p.pageNo;
            if (!dm->ValidPageNo(pageNo)) {
                return false;
            }
            ptOnPage = p.points[0];
            pt = dm->CvtToScreen(pageNo, VecLast(p.points));
            args.polyLinePoints = &p.points;
            SetInkSnapArgs(p, args);
            return true;
        }
        case AnnotPlacementKind::Text:
            if (type != AnnotationType::Text) {
                return false;
            }
            break;
        case AnnotPlacementKind::FreeText:
            if (type != AnnotationType::FreeText) {
                return false;
            }
            break;
        case AnnotPlacementKind::Stamp:
            if (type != AnnotationType::Stamp) {
                return false;
            }
            break;
        case AnnotPlacementKind::Caret:
            if (type != AnnotationType::Caret) {
                return false;
            }
            break;
        case AnnotPlacementKind::FileAttachment:
            if (type != AnnotationType::FileAttachment) {
                return false;
            }
            break;
        default:
            return false;
    }
    pt = p.pos;
    pageNo = dm->GetPageNoByPoint(pt);
    if (pageNo < 0) {
        return false;
    }
    ptOnPage = dm->CvtFromScreen(pt, pageNo);
    if (p.kind == AnnotPlacementKind::FreeText && p.rect.dx > 0 && p.rect.dy > 0) {
        // create the annotation exactly as big as the previewed box
        SetFreeTextBox(args, dm, pageNo, ptOnPage, p.rect.Size());
    }
    return dm->ValidPageNo(pageNo);
}

bool CommitShapePlacement(MainWindow* win) {
    if (!win) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    if (!IsPlacingShapeAnnotation(win) || !dm || !dm->ValidPageNo(p.pageNo)) {
        return false;
    }
    Rect screenRect = ShapePlacementScreenRect(p, dm);
    int minSize = std::max(DpiScale(4), 2);
    if (screenRect.dx < minSize || screenRect.dy < minSize) {
        return false;
    }
    RectF pageRect = dm->CvtFromScreen(screenRect, p.pageNo);
    if (pageRect.IsEmpty()) {
        return false;
    }

    p.rect = pageRect;
    Point pt = ShapePlacementEnd(p, dm);
    CommitPlacementCommand(win, pt);
    return true;
}

// A click outside every page is consumed but leaves the mode active. A valid
// click re-enters the command path with the original command id so custom
// color/openEdit arguments are retained.
bool PlacePointAnnotationAt(MainWindow* win, Point pt) {
    if (!IsPlacingPointAnnotation(win)) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    if (!dm || !dm->ValidPageNo(pageNo)) {
        return true;
    }
    win->annotPlacement.pos = pt;
    CommitPlacementCommand(win, pt);
    return true;
}

bool AnnotationPlacementOnSetCursor(MainWindow* win) {
    if (!IsPlacingAnnotation(win) || KindOf(win) == AnnotPlacementKind::Highlighter) {
        return false;
    }
    SetPlacementCursor(win);
    return true;
}

bool AppendInkPoint(MainWindow* win, DisplayModel* dm, Point pt) {
    AnnotPlacement& p = win->annotPlacement;
    int pageNo = p.pageNo;
    if (!dm || !dm->ValidPageNo(pageNo) || dm->GetPageNoByPoint(pt) != pageNo || len(p.strokeCounts) == 0) {
        return false;
    }
    if (VecLast(p.strokeCounts) > 0) {
        Point previous = dm->CvtToScreen(pageNo, VecLast(p.points));
        if (previous == pt) {
            return false;
        }
    }
    VecAppend(p.points, dm->CvtFromScreen(pt, pageNo));
    VecLast(p.strokeCounts)++;
    win->RedrawCanvas();
    return true;
}

//--- eraser runtime options (Eraser's Tool Properties strip) ---------------
static int gInkEraserRadius = kInkEraserRadiusPx;
static bool gInkEraserWhole = false;

int InkEraserRadiusPx() {
    return gInkEraserRadius;
}

void SetInkEraserRadiusPx(int px) {
    gInkEraserRadius = limitValue(px, kInkEraserRadiusMin, kInkEraserRadiusMax);
}

bool InkEraserWholeStroke() {
    return gInkEraserWhole;
}

void SetInkEraserWholeStroke(bool whole) {
    gInkEraserWhole = whole;
}

// --- pending ink overlay ---------------------------------------------------
//
// A stroke is committed to the PDF the moment the pen lifts, but the page
// bitmap that shows it only comes back from MuPDF a moment later (on a slow
// CPU with a heavy page, long enough to see). The live preview is cleared by
// the commit, so without this the stroke blinks out and then pops back in.
// The just-committed strokes are kept here, in page coordinates, and painted
// over the page by the placement overlay until the fresh page bitmap has them.

struct PendingInkStroke {
    MainWindow* win = nullptr;
    DisplayModel* dm = nullptr;
    int pageNo = -1;
    bool highlight = false;
    // the style the stroke was committed with, kept here so the overlay can
    // never draw it in a color or width different from the annotation's
    Color color = kInkDefaultColor;
    int borderWidth = 0;
    // render generation of the commit (see AnnotationPlacementInkCommitted);
    // 0 while the annotation has not reached the engine yet
    int commitGen = 0;
    Vec<PointF> points;
    Vec<int> strokeCounts;
};

static Vec<PendingInkStroke*> gPendingInkStrokes;

static void FreePendingInkStroke(PendingInkStroke* st) {
    delete st;
}

void AnnotationPlacementKeepInkVisible(MainWindow* win) {
    DisplayModel* dm = win ? win->AsFixed() : nullptr;
    if (!dm) {
        return;
    }
    AnnotPlacement& p = win->annotPlacement;
    if (p.pageNo < 0 || len(p.points) == 0 || len(p.strokeCounts) == 0) {
        return;
    }
    // one page at a time: drop pending strokes of another page or document
    for (int i = len(gPendingInkStrokes) - 1; i >= 0; i--) {
        PendingInkStroke* st = gPendingInkStrokes[i];
        if (st->win != win) {
            continue;
        }
        if (st->dm != dm || st->pageNo != p.pageNo) {
            VecRemoveAt(gPendingInkStrokes, i);
            FreePendingInkStroke(st);
        }
    }
    // bounded: a pen faster than the renderer must not pile up strokes forever
    constexpr int kMaxPending = 48;
    int nForWin = 0;
    for (PendingInkStroke* st : gPendingInkStrokes) {
        if (st->win == win) {
            nForWin++;
        }
    }
    if (nForWin >= kMaxPending) {
        for (int i = 0; i < len(gPendingInkStrokes); i++) {
            if (gPendingInkStrokes[i]->win == win) {
                FreePendingInkStroke(gPendingInkStrokes[i]);
                VecRemoveAt(gPendingInkStrokes, i);
                break;
            }
        }
    }
    auto* st = new PendingInkStroke();
    st->win = win;
    st->dm = dm;
    st->pageNo = p.pageNo;
    st->highlight = OrigCommandId(p.cmdId) == CmdInkHighlighter;
    // the exact color and width SetAnnotCreateArgs will create the annotation
    // with on this pen-up; a later click must not restyle the overlay copy
    {
        auto& a = gSettings->annotations;
        ParsedColor* pc = GetParsedColor(st->highlight ? a.markerColor : a.inkColor);
        st->color = (pc && pc->parsedOk) ? pc->col : kInkDefaultColor;
        st->borderWidth = st->highlight ? a.markerBorderWidth : a.inkBorderWidth;
    }
    st->points = p.points;
    st->strokeCounts = p.strokeCounts;
    VecAppend(gPendingInkStrokes, st);
}

void AnnotationPlacementInkCommitted(MainWindow* win, DisplayModel* dm, int pageNo) {
    if (!gRenderCache) {
        return;
    }
    gRenderCache->BumpInkCommitGen();
    int gen = gRenderCache->InkCommitGen();
    for (int i = len(gPendingInkStrokes) - 1; i >= 0; i--) {
        PendingInkStroke* st = gPendingInkStrokes[i];
        if (st->win == win && st->dm == dm && st->pageNo == pageNo && st->commitGen == 0) {
            st->commitGen = gen;
            return;
        }
    }
}

bool AnnotationPlacementPendingInkRendered(MainWindow* win, DisplayModel* dm, int pageNo, int paintedGen) {
    int curGen = gRenderCache ? gRenderCache->InkCommitGen() : 0;
    bool anyLeft = false;
    for (int i = len(gPendingInkStrokes) - 1; i >= 0; i--) {
        PendingInkStroke* st = gPendingInkStrokes[i];
        if (st->win != win || st->dm != dm || st->pageNo != pageNo) {
            continue;
        }
        // 0: the commit never reached the engine, nothing new is missing
        int needGen = st->commitGen != 0 ? st->commitGen : curGen;
        if (needGen <= paintedGen) {
            VecRemoveAt(gPendingInkStrokes, i);
            FreePendingInkStroke(st);
        } else {
            anyLeft = true;
        }
    }
    return !anyLeft;
}

int AnnotationPlacementPendingInkCount(MainWindow* win, DisplayModel* dm) {
    int n = 0;
    for (PendingInkStroke* st : gPendingInkStrokes) {
        if (st->win == win && st->dm == dm) {
            n++;
        }
    }
    return n;
}

bool AnnotationPlacementPendingInkAt(MainWindow* win, DisplayModel* dm, int idx, int& pageNo, bool& highlight,
                                     Vec<PointF>& points, Vec<int>& strokeCounts, Color& color, int& borderWidth) {
    int n = 0;
    for (PendingInkStroke* st : gPendingInkStrokes) {
        if (st->win != win || st->dm != dm) {
            continue;
        }
        if (n == idx) {
            pageNo = st->pageNo;
            highlight = st->highlight;
            color = st->color;
            borderWidth = st->borderWidth;
            points = st->points;
            strokeCounts = st->strokeCounts;
            return true;
        }
        n++;
    }
    return false;
}

// the mouse capture went away mid-stroke: end that stroke like a mouse-up
bool AnnotationPlacementOnCaptureLost(MainWindow* win) {
    if (!win) {
        return false;
    }
    AnnotPlacement& p = win->annotPlacement;
    if (!p.mouseDown) {
        return false;
    }
    switch (p.kind) {
        case AnnotPlacementKind::Ink: {
            int cmdId = p.cmdId;
            p.mouseDown = false;
            FinishInkAnnotationPlacement(win);
            StartAnnotationPlacement(win, cmdId);
            return true;
        }
        case AnnotPlacementKind::Eraser:
            p.mouseDown = false;
            AnnotationPlacementEraseEnd(win);
            return true;
        case AnnotPlacementKind::Shape:
            p.mouseDown = false;
            ScheduleRepaint(win, 0);
            return true;
        default:
            break;
    }
    return false;
}

// Removes the ink under pt: strokes not yet committed and those of saved ink
// annotations. Works with the eraser tool and with a pen's eraser end while
// the ink tool is on.
bool AnnotationPlacementEraseAt(MainWindow* win, Point pt) {
    if (!IsPlacingInkAnnotation(win) && !IsPlacingEraser(win)) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    WindowTab* tab = win->CurrentTab();
    EngineBase* engine = dm ? dm->GetEngine() : nullptr;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    if (!dm || !tab || !engine || !dm->ValidPageNo(pageNo)) {
        return true;
    }

    PointF pagePt = dm->CvtFromScreen(pt, pageNo);
    float radius = (float)DpiScale(InkEraserRadiusPx()) / PxPerPagePt(dm, pageNo);
    bool wholeStroke = InkEraserWholeStroke();
    AnnotPlacement& p = win->annotPlacement;
    bool pendingChanged = false;
    if (p.pageNo == pageNo) {
        pendingChanged = EraseInkStrokes(p.strokeCounts, p.points, pagePt, radius, wholeStroke);
        if (len(p.strokeCounts) == 0) {
            p.pageNo = -1;
        }
    }

    bool savedChanged = false;
    Vec<Annotation*> annots;
    EngineMupdfGetLoadedAnnotations(engine, annots);
    for (Annotation* annot : annots) {
        if (Type(annot) != AnnotationType::Ink || PageNo(annot) != pageNo) {
            continue;
        }
        // a drag erases at many points: skip strokes that are far away without
        // asking the document, which a render may be holding
        RectF area = GetRect(annot);
        area.Inflate(radius, radius);
        if (!area.Contains(pagePt)) {
            continue;
        }
        InkEraseResult result = EraseAnnotationInk(annot, pagePt, radius, wholeStroke);
        if (result == InkEraseResult::Empty) {
            DeleteAnnotationFromUI(annot);
            savedChanged = true;
        } else if (result == InkEraseResult::Changed) {
            savedChanged = true;
        }
    }
    if (savedChanged) {
        RefreshAnnotationLists(tab);
        RerenderTabPage(tab, pageNo);
        if (!p.erasing) {
            ToolbarUpdateStateForWindow(win, true);
        }
    } else if (pendingChanged) {
        win->RedrawCanvas();
    }
    return true;
}

// A drag of the eraser (or of a pen's eraser end) is one undo step
void AnnotationPlacementEraseDown(MainWindow* win, Point pt) {
    AnnotPlacement& p = win->annotPlacement;
    if (p.erasing) {
        AnnotationPlacementEraseMove(win, pt);
        return;
    }
    p.erasing = true;
    p.pos = pt;
    BeginPdfEditOperation(win, "Erase ink");
    AnnotationPlacementEraseAt(win, pt);
}

// Erases along the way from the last point: a fast drag moves further between
// two mouse moves than the eraser is wide
void AnnotationPlacementEraseMove(MainWindow* win, Point pt) {
    AnnotPlacement& p = win->annotPlacement;
    if (!p.erasing) {
        return;
    }
    Point from = p.pos;
    if (from == pt) {
        return;
    }
    p.pos = pt;
    int dx = pt.x - from.x;
    int dy = pt.y - from.y;
    int step = std::max(DpiScale(InkEraserRadiusPx()), 1);
    int n = std::max((std::max(abs(dx), abs(dy)) + step - 1) / step, 1);
    for (int i = 1; i <= n && p.erasing; i++) {
        AnnotationPlacementEraseAt(win, {from.x + (dx * i / n), from.y + (dy * i / n)});
    }
}

// Ends the undo step of an erase drag. Safe to call when none is under way: a
// drag can end in many ways (button up, lost capture, Esc, another tool)
void AnnotationPlacementEraseEnd(MainWindow* win) {
    if (!win || !win->annotPlacement.erasing) {
        return;
    }
    win->annotPlacement.erasing = false;
    EndPdfEditOperation(win);
    ToolbarUpdateStateForWindow(win, true);
}

bool CancelAnnotationPlacement(MainWindow* win) {
    if (!IsPlacingAnnotation(win)) {
        return false;
    }
    AnnotPlacement& p = win->annotPlacement;
    AnnotationPlacementEraseEnd(win);
    ReleasePlacementCapture(win);
    Kind group = NotifGroupForKind(p.kind);
    p.Reset();
    if (group) {
        RemoveNotificationsForGroup(win, group);
    }
    HideAnnotationHoverOverlay(win);
    ScheduleRepaint(win, 0);
    RestoreCanvasCursor(win);
    ToolbarUpdateStateForWindow(win, false);
    return true;
}

void CommitPlacementCommand(MainWindow* win, Point pt) {
    int cmdId = win->annotPlacement.cmdId;
    PlacementRunCreateCmd(win, cmdId, pt);
    CancelAnnotationPlacement(win);
}

// The first page click anchors the preview. A second click on that page
// executes the original command with both endpoints; a click anywhere else
// cancels the mode because a PDF line annotation cannot span pages.
static bool HandleLineClick(MainWindow* win, Point pt, bool isShift) {
    if (!IsPlacingLineAnnotation(win)) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    bool started = p.pageNo > 0;
    if (!dm || !dm->ValidPageNo(pageNo) || (started && pageNo != p.pageNo)) {
        CancelAnnotationPlacement(win);
        return true;
    }
    if (!started) {
        p.pageNo = pageNo;
        p.start = dm->CvtFromScreen(pt, pageNo);
        p.end = pt;
        ScheduleRepaint(win, 0);
        return true;
    }
    p.end = isShift ? SnapLineEndpoint(dm->CvtToScreen(pageNo, p.start), pt) : pt;
    CommitPlacementCommand(win, pt);
    return true;
}

// Each page click commits a vertex and starts previewing the next segment.
// A click off that page cancels the whole path, matching line placement.
// Ctrl+click commits the vertex and then closes the shape, repeating the first
// point so the last segment runs back to it (issue #6119).
static bool HandlePolyLineClick(MainWindow* win, Point pt, bool isShift, bool isCtrl) {
    if (!IsPlacingPolyLineAnnotation(win)) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    bool started = len(p.points) > 0;
    if (!dm || !dm->ValidPageNo(pageNo) || (started && pageNo != p.pageNo)) {
        CancelAnnotationPlacement(win);
        return true;
    }
    if (!started) {
        p.pageNo = pageNo;
    }
    if (started && isShift) {
        pt = SnapLineEndpoint(dm->CvtToScreen(pageNo, p.points[len(p.points) - 1]), pt);
    }
    VecAppend(p.points, dm->CvtFromScreen(pt, pageNo));
    p.end = pt;
    // one point plus this click is a single segment; closing it would just
    // double back on itself, so let it keep collecting vertices instead
    bool close = isCtrl && len(p.points) > 2;
    if (close) {
        // by value: VecAppend takes a reference, and growing the vec frees the
        // buffer that reference would point into
        PointF first = p.points[0];
        VecAppend(p.points, first);
        CommitPlacementCommand(win, dm->CvtToScreen(pageNo, first));
        return true;
    }
    ScheduleRepaint(win, 0);
    return true;
}

static bool HandleShapeDown(MainWindow* win, Point pt, bool isShift) {
    if (!IsPlacingShapeAnnotation(win)) {
        return false;
    }
    PlacementFocusFrame(win);
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    bool started = p.pageNo > 0;
    if (!dm || !dm->ValidPageNo(pageNo) || (started && pageNo != p.pageNo)) {
        CancelAnnotationPlacement(win);
        return true;
    }

    p.end = pt;
    p.constrain = isShift;
    if (started) {
        CommitShapePlacement(win);
        return true;
    }

    p.pageNo = pageNo;
    p.start = dm->CvtFromScreen(pt, pageNo);
    p.mouseDown = true;
    p.didDrag = false;
    PlacementCaptureMouse(win);
    ScheduleRepaint(win, 0);
    return true;
}

static bool HandleShapeUp(MainWindow* win, Point pt, bool isShift) {
    if (!IsPlacingShapeAnnotation(win) || !win->annotPlacement.mouseDown) {
        return false;
    }
    AnnotPlacement& p = win->annotPlacement;
    p.mouseDown = false;
    PlacementReleaseMouse(win);
    DisplayModel* dm = win->AsFixed();
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    if (!dm || pageNo != p.pageNo) {
        CancelAnnotationPlacement(win);
        return true;
    }

    p.end = pt;
    p.constrain = isShift;
    Point start = dm->CvtToScreen(pageNo, p.start);
    if (p.didDrag || IsDragDistance(pt.x, start.x, pt.y, start.y)) {
        CommitShapePlacement(win);
    } else {
        ScheduleRepaint(win, 0);
    }
    return true;
}

static void RestartInkHold(MainWindow* win, Point pt) {
    AnnotPlacement& p = win->annotPlacement;
    p.inkHoldAnchor = pt;
    p.inkHoldMs = 0;
    PlacementArmInkHoldTimer(win);
}

// The stroke being drawn, in screen coordinates. Each stroke is its own
// annotation, but take the last one in case strokes ever accumulate.
static void CurrentInkStrokeOnScreen(AnnotPlacement& p, DisplayModel* dm, Vec<PointF>& out) {
    int count = len(p.strokeCounts) > 0 ? VecLast(p.strokeCounts) : 0;
    int from = std::max(len(p.points) - count, 0);
    for (int i = from; i < len(p.points); i++) {
        Point s = dm->CvtToScreen(p.pageNo, p.points[i]);
        VecAppend(out, PointF{(float)s.x, (float)s.y});
    }
}

// The pen has been held still for kInkHoldMs: if the stroke so far looks like
// a line, rectangle, ellipse, triangle or quadrilateral it becomes that shape.
// Recognized on screen, so the tolerances are what the hand did, not the page.
void AnnotationPlacementInkHoldElapsed(MainWindow* win) {
    DisplayModel* dm = win ? win->AsFixed() : nullptr;
    if (!dm || !IsPlacingInkAnnotation(win)) {
        return;
    }
    AnnotPlacement& p = win->annotPlacement;
    if (!p.mouseDown || p.inkShape != 0 || p.inkShiftLine || OrigCommandId(p.cmdId) == CmdInkHighlighter ||
        !dm->ValidPageNo(p.pageNo)) {
        return;
    }
    Vec<PointF> stroke;
    CurrentInkStrokeOnScreen(p, dm, stroke);
    InkShape shape;
    if (!RecognizeInkShape(stroke, shape)) {
        return;
    }
    p.inkShape = (int)shape.kind;
    VecClear(p.inkShapePoints);
    for (PointF s : shape.points) {
        Point sp{(int)roundf(s.x), (int)roundf(s.y)};
        VecAppend(p.inkShapePoints, dm->CvtFromScreen(sp, p.pageNo));
    }
    logf("ink: held stroke snapped to shape %d\n", p.inkShape);
    ScheduleRepaint(win, 0);
}

// ng has no per-window timer: its shell tick counts the hold instead
void AnnotationPlacementInkHoldTick(MainWindow* win, int elapsedMs) {
    if (!win || !IsPlacingInkAnnotation(win)) {
        return;
    }
    AnnotPlacement& p = win->annotPlacement;
    if (!p.mouseDown || p.inkShape != 0) {
        return;
    }
    p.inkHoldMs += elapsedMs;
    if (p.inkHoldMs >= kInkHoldMs) {
        AnnotationPlacementInkHoldElapsed(win);
    }
}

// The snapped shape's outline on screen, for the preview. closed: the last
// point joins the first.
bool InkSnapOutline(MainWindow* win, DisplayModel* dm, Vec<Point>& out, bool& closed) {
    AnnotPlacement& p = win->annotPlacement;
    if (p.inkShape == 0 || len(p.inkShapePoints) < 2 || !dm->ValidPageNo(p.pageNo)) {
        return false;
    }
    auto kind = (InkShapeKind)p.inkShape;
    Vec<Point> pts;
    for (PointF pp : p.inkShapePoints) {
        VecAppend(pts, dm->CvtToScreen(p.pageNo, pp));
    }
    closed = kind != InkShapeKind::Line;
    if (kind == InkShapeKind::Line || kind == InkShapeKind::Polygon) {
        out = pts;
        return true;
    }
    Rect r = Rect::FromXY(pts[0], pts[1]);
    if (kind == InkShapeKind::Rect) {
        VecAppend(out, Point{r.x, r.y});
        VecAppend(out, Point{r.x + r.dx, r.y});
        VecAppend(out, Point{r.x + r.dx, r.y + r.dy});
        VecAppend(out, Point{r.x, r.y + r.dy});
        return true;
    }
    float cx = r.x + r.dx / 2.f;
    float cy = r.y + r.dy / 2.f;
    constexpr int kSteps = 64;
    for (int i = 0; i < kSteps; i++) {
        float a = 2 * 3.14159265f * i / kSteps;
        VecAppend(out, Point{(int)roundf(cx + r.dx / 2.f * cosf(a)), (int)roundf(cy + r.dy / 2.f * sinf(a))});
    }
    return true;
}

// Replaces the ink stroke with the shape it snapped to, created like the
// shape tools create theirs so it saves and undoes the same way
static void CommitInkShape(MainWindow* win, DisplayModel* dm) {
    AnnotPlacement& p = win->annotPlacement;
    auto kind = (InkShapeKind)p.inkShape;
    Vec<PointF> pts = p.inkShapePoints;
    Point end = dm->CvtToScreen(p.pageNo, VecLast(pts));
    VecClear(p.points);
    VecClear(p.strokeCounts);
    switch (kind) {
        case InkShapeKind::Line:
            p.kind = AnnotPlacementKind::Line;
            p.cmdId = CmdCreateAnnotLine;
            p.start = pts[0];
            p.end = end;
            break;
        case InkShapeKind::Rect:
        case InkShapeKind::Ellipse: {
            p.kind = AnnotPlacementKind::Shape;
            p.cmdId = kind == InkShapeKind::Rect ? CmdCreateAnnotSquare : CmdCreateAnnotCircle;
            float x0 = std::min(pts[0].x, pts[1].x);
            float y0 = std::min(pts[0].y, pts[1].y);
            p.rect = RectF{x0, y0, fabsf(pts[1].x - pts[0].x), fabsf(pts[1].y - pts[0].y)};
            if (p.rect.IsEmpty()) {
                return;
            }
            end = dm->CvtToScreen(p.pageNo, p.rect).BR();
            break;
        }
        case InkShapeKind::Polygon:
            p.kind = AnnotPlacementKind::PolyLine;
            p.cmdId = CmdCreateAnnotPolygon;
            p.points = pts;
            break;
        default:
            return;
    }
    CommitPlacementCommand(win, end);
}

// Pen + Shift: the current stroke is just a straight line from where the pen
// went down to the pointer. Collapses the going stroke to [start, pt] so the
// live preview is the exact line that is committed on pen-up.
static void SetInkShiftLineEnd(DisplayModel* dm, MainWindow* win, Point pt) {
    AnnotPlacement& p = win->annotPlacement;
    int count = len(p.strokeCounts) > 0 ? VecLast(p.strokeCounts) : 0;
    if (count <= 0 || !dm || !dm->ValidPageNo(p.pageNo)) {
        return;
    }
    int startIdx = len(p.points) - count;
    if (startIdx < 0) {
        return;
    }
    if (len(p.points) > startIdx + 1) {
        VecRemoveAtN(p.points, startIdx + 1, len(p.points) - startIdx - 1);
    }
    VecAppend(p.points, dm->CvtFromScreen(pt, p.pageNo));
    VecLast(p.strokeCounts) = len(p.points) - startIdx;
}

static bool HandleInkDown(MainWindow* win, Point pt, bool isShift) {
    if (!IsPlacingInkAnnotation(win)) {
        return false;
    }
    PlacementFocusFrame(win);
    DisplayModel* dm = win->AsFixed();
    AnnotPlacement& p = win->annotPlacement;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    bool started = p.pageNo > 0;
    if (!dm || !dm->ValidPageNo(pageNo) || (started && pageNo != p.pageNo)) {
        CancelAnnotationPlacement(win);
        return true;
    }
    if (p.mouseDown) {
        return true;
    }
    if (!started) {
        p.pageNo = pageNo;
    }
    // Measure the pause, not the duration of the next stroke. A new tool
    // session always starts a new group, even in the same window.
    static u64 nextInkGroupId = 0;
    int delay = gSettings->annotations.inkGroupDelay;
    if (delay <= 0) {
        p.inkGroupId = 0;
    } else if (!p.inkGroupId || GetTickCount64() - p.inkReleasedAt > (u64)delay) {
        p.inkGroupId = ++nextInkGroupId;
    }
    VecAppend(p.strokeCounts, 0);
    p.mouseDown = true;
    // Pen with Shift held: a straight line from here to the pointer
    p.inkShiftLine = isShift && OrigCommandId(p.cmdId) == CmdCreateAnnotInk;
    AppendInkPoint(win, dm, pt);
    PlacementCaptureMouse(win);
    p.inkShape = 0;
    VecClear(p.inkShapePoints);
    RestartInkHold(win, pt);
    return true;
}

static bool HandleInkUp(MainWindow* win, Point pt) {
    if (!IsPlacingInkAnnotation(win) || !win->annotPlacement.mouseDown) {
        return false;
    }
    AnnotPlacement& p = win->annotPlacement;
    DisplayModel* dm = win->AsFixed();
    int cmdId = p.cmdId;
    if (p.inkShape != 0 && dm && dm->ValidPageNo(p.pageNo)) {
        p.mouseDown = false;
        PlacementReleaseMouse(win);
        CommitInkShape(win, dm);
        // still drawing: the ink tool stays on for the next stroke
        CancelAnnotationPlacement(win);
        StartAnnotationPlacement(win, cmdId);
        return true;
    }
    if (p.inkShiftLine && dm && dm->ValidPageNo(p.pageNo)) {
        SetInkShiftLineEnd(dm, win, pt);
        p.inkShiftLine = false;
    } else {
        AppendInkPoint(win, dm, pt);
    }
    // the stroke stays painted over the page until the re-rendered page bitmap
    // has it, so lifting the pen never blinks the ink out
    AnnotationPlacementKeepInkVisible(win);
    p.mouseDown = false;
    PlacementReleaseMouse(win);
    // The commit resets placement. Carry the group only across this
    // automatic restart, never across Esc, tool changes or snapped shapes.
    u64 groupId = p.inkGroupId;
    u64 releasedAt = GetTickCount64();
    FinishInkAnnotationPlacement(win);
    StartAnnotationPlacement(win, cmdId);
    p.inkGroupId = groupId;
    p.inkReleasedAt = releasedAt;
    return true;
}

// A press beside the pages erases nothing but keeps the eraser on
static bool HandleEraserDown(MainWindow* win, Point pt) {
    if (!IsPlacingEraser(win)) {
        return false;
    }
    PlacementFocusFrame(win);
    AnnotPlacement& p = win->annotPlacement;
    if (p.mouseDown) {
        return true;
    }
    p.mouseDown = true;
    PlacementCaptureMouse(win);
    AnnotationPlacementEraseDown(win, pt);
    return true;
}

static bool HandleEraserUp(MainWindow* win, Point pt) {
    if (!IsPlacingEraser(win) || !win->annotPlacement.mouseDown) {
        return false;
    }
    AnnotationPlacementEraseMove(win, pt);
    win->annotPlacement.mouseDown = false;
    PlacementReleaseMouse(win);
    AnnotationPlacementEraseEnd(win);
    return true;
}

bool AnnotationPlacementOnLeftDown(MainWindow* win, Point pt, bool isShift, bool isCtrl) {
    switch (KindOf(win)) {
        case AnnotPlacementKind::Ink:
            HandleInkDown(win, pt, isShift);
            return true;
        case AnnotPlacementKind::Eraser:
            HandleEraserDown(win, pt);
            return true;
        case AnnotPlacementKind::Shape:
            HandleShapeDown(win, pt, isShift);
            return true;
        case AnnotPlacementKind::Line:
            PlacementFocusFrame(win);
            HandleLineClick(win, pt, isShift);
            return true;
        case AnnotPlacementKind::PolyLine:
            PlacementFocusFrame(win);
            HandlePolyLineClick(win, pt, isShift, isCtrl);
            return true;
        case AnnotPlacementKind::Text:
        case AnnotPlacementKind::FreeText:
        case AnnotPlacementKind::Stamp:
        case AnnotPlacementKind::Caret:
        case AnnotPlacementKind::FileAttachment:
            PlacementFocusFrame(win);
            PlacePointAnnotationAt(win, pt);
            return true;
        default:
            return false;
    }
}

bool AnnotationPlacementOnLeftUp(MainWindow* win, Point pt, bool isShift) {
    if (HandleInkUp(win, pt) || HandleEraserUp(win, pt)) {
        return true;
    }
    return HandleShapeUp(win, pt, isShift);
}

bool AnnotationPlacementOnLeftDblClk(MainWindow* win, Point pt) {
    if (IsPlacingInkAnnotation(win)) {
        HandleInkDown(win, pt, false);
        return true;
    }
    // a quick second press comes as a double click
    if (HandleEraserDown(win, pt)) {
        return true;
    }
    if (IsPlacingPolyLineAnnotation(win)) {
        PlacementFocusFrame(win);
        FinishPolyLineAnnotationPlacement(win);
        return true;
    }
    return false;
}

bool AnnotationPlacementOnRightDown(MainWindow* win) {
    if (!IsPlacingPolyLineAnnotation(win)) {
        return false;
    }
    PlacementFocusFrame(win);
    FinishPolyLineAnnotationPlacement(win);
    return true;
}

// The highlighter leaves the mouse to text selection, which it acts on when
// a selection is finished.
void AnnotationPlacementOnSelectionStop(MainWindow* win) {
    if (KindOf(win) != AnnotPlacementKind::Highlighter) {
        return;
    }
    WindowTab* tab = win->CurrentTab();
    if (!tab || !tab->selectionOnPage || !win->showSelection) {
        return;
    }
    PlacementRunCreateCmd(win, win->annotPlacement.cmdId, Point{});
}

// Enter/Space finish polyline; Enter finishes ink. Starting another placement
// while ink has strokes also finishes it so the drawing isn't thrown away.
bool FinishAnnotationPlacement(MainWindow* win) {
    AnnotPlacementKind kind = KindOf(win);
    if (kind == AnnotPlacementKind::PolyLine) {
        AnnotPlacement& p = win->annotPlacement;
        if (len(p.points) < 2) {
            return true;
        }
        DisplayModel* dm = win->AsFixed();
        if (!dm || !dm->ValidPageNo(p.pageNo)) {
            CancelAnnotationPlacement(win);
            return true;
        }
        Point pt = dm->CvtToScreen(p.pageNo, VecLast(p.points));
        CommitPlacementCommand(win, pt);
        return true;
    }
    if (kind == AnnotPlacementKind::Ink) {
        AnnotPlacement& p = win->annotPlacement;
        if (len(p.points) == 0) {
            CancelAnnotationPlacement(win);
            return true;
        }
        DisplayModel* dm = win->AsFixed();
        if (!dm || !dm->ValidPageNo(p.pageNo)) {
            CancelAnnotationPlacement(win);
            return true;
        }
        p.mouseDown = false;
        ReleasePlacementCapture(win);
        Point pt = dm->CvtToScreen(p.pageNo, VecLast(p.points));
        CommitPlacementCommand(win, pt);
        return true;
    }
    return false;
}

TempStr PointPlacementDumpLineTemp(MainWindow* win, AnnotPlacementKind kind, Str key, bool svgCursor) {
    bool active = KindOf(win) == kind;
    if (!win) {
        if (svgCursor) {
            return fmt("%s active=0 notification=0 cursor=0 cmd=0 message=\n", key);
        }
        return fmt("%s active=0 notification=0 cursor=0 preview=0 cmd=0 message=\n", key);
    }
    NotificationWnd* notif = active ? GetNotificationForGroup(win, NotifGroupForKind(kind)) : nullptr;
    Str message = NotificationGetMessageTemp(notif);
    bool cursor = PlacementDumpCursor(win, kind, active);
    int cmdOut = active ? win->annotPlacement.cmdId : 0;
    if (svgCursor) {
        return fmt("%s active=%d notification=%d cursor=%d cmd=%d message=%s\n", key, active ? 1 : 0, notif ? 1 : 0,
                   cursor ? 1 : 0, cmdOut, message);
    }
    DisplayModel* dm = active ? win->AsFixed() : nullptr;
    Point pt = win->annotPlacement.pos;
    int pageNo = dm ? dm->GetPageNoByPoint(pt) : -1;
    bool preview = active && dm && dm->ValidPageNo(pageNo);
    return fmt("%s active=%d notification=%d cursor=%d preview=%d cmd=%d message=%s\n", key, active ? 1 : 0,
               notif ? 1 : 0, cursor ? 1 : 0, preview ? 1 : 0, cmdOut, message);
}

TempStr EraserPlacementDumpLineTemp(MainWindow* win) {
    bool active = IsPlacingEraser(win);
    NotificationWnd* notif = active ? GetNotificationForGroup(win, kNotifEraserPlacement) : nullptr;
    Str message = NotificationGetMessageTemp(notif);
    bool cursor = PlacementDumpCursor(win, AnnotPlacementKind::Eraser, active);
    bool erasing = win && win->annotPlacement.erasing;
    return fmt("eraserPlacement active=%d notification=%d cursor=%d erasing=%d cmd=%d message=%s\n", active ? 1 : 0,
               notif ? 1 : 0, cursor ? 1 : 0, erasing ? 1 : 0, active ? win->annotPlacement.cmdId : 0, message);
}

bool AnnotationPlacementOnMouseMove(MainWindow* win, Point pt, bool isShift, bool lButtonDown) {
    if (!IsPlacingAnnotation(win) || KindOf(win) == AnnotPlacementKind::Highlighter) {
        return false;
    }
    // a right-drag pan or a middle-click scroll under way keeps its moves
    if (win->mouseAction == MouseAction::Dragging || win->mouseAction == MouseAction::Scrolling) {
        return false;
    }
    DisplayModel* dm = win->AsFixed();
    if (!dm) {
        return true;
    }
    if (win->annotationUnderCursor) {
        win->annotationUnderCursor = nullptr;
        if (IsPlacingPointAnnotation(win)) {
            ScheduleRepaint(win, 0);
        }
    }
    PlacementHideHover(win);
    SetPlacementCursor(win);

    AnnotPlacement& p = win->annotPlacement;
    // the button went up without us seeing it (the up was lost or another
    // window took the mouse): finish the drag here instead of waiting forever
    if (p.mouseDown && !lButtonDown &&
        (p.kind == AnnotPlacementKind::Ink || p.kind == AnnotPlacementKind::Eraser ||
         p.kind == AnnotPlacementKind::Shape)) {
        AnnotationPlacementOnLeftUp(win, pt, isShift);
        return true;
    }
    switch (p.kind) {
        case AnnotPlacementKind::Ink:
            if (p.mouseDown && lButtonDown) {
                if (p.inkShape != 0) {
                    // the shape is set; moving on only drags a line's end
                    if (p.inkShape == (int)InkShapeKind::Line && len(p.inkShapePoints) == 2 &&
                        dm->GetPageNoByPoint(pt) == p.pageNo) {
                        p.inkShapePoints[1] = dm->CvtFromScreen(pt, p.pageNo);
                        ScheduleRepaint(win, 0);
                    }
                    break;
                }
                if (OrigCommandId(p.cmdId) == CmdCreateAnnotInk && isShift && len(p.strokeCounts) > 0) {
                    // Pen + Shift: straight line from the stroke's start to here
                    p.inkShiftLine = true;
                    SetInkShiftLineEnd(dm, win, pt);
                    RestartInkHold(win, pt);
                    win->RedrawCanvas();
                    break;
                }
                p.inkShiftLine = false;
                AppendInkPoint(win, dm, pt);
                int slack = DpiScale(kInkHoldSlackPx);
                if (abs(pt.x - p.inkHoldAnchor.x) > slack || abs(pt.y - p.inkHoldAnchor.y) > slack) {
                    // still moving: the hold counts from here
                    RestartInkHold(win, pt);
                }
            }
            break;
        case AnnotPlacementKind::Eraser:
            if (p.mouseDown && lButtonDown) {
                AnnotationPlacementEraseMove(win, pt);
            }
            break;
        case AnnotPlacementKind::Shape:
            if (p.pageNo > 0) {
                if (p.mouseDown) {
                    Point start = dm->CvtToScreen(p.pageNo, p.start);
                    if (IsDragDistance(pt.x, start.x, pt.y, start.y)) {
                        p.didDrag = true;
                    }
                }
                if (pt != p.end || isShift != p.constrain) {
                    p.end = pt;
                    p.constrain = isShift;
                    ScheduleRepaint(win, 0);
                }
            }
            break;
        case AnnotPlacementKind::Line:
            if (p.pageNo > 0) {
                Point start = dm->CvtToScreen(p.pageNo, p.start);
                Point end = isShift ? SnapLineEndpoint(start, pt) : pt;
                // Compare the snapped point, not the pointer: Shift at the same
                // spot still has to move the preview, and releasing it has to put it back.
                if (end != p.end) {
                    p.end = end;
                    ScheduleRepaint(win, 0);
                }
            }
            break;
        case AnnotPlacementKind::PolyLine:
            if (len(p.points) > 0) {
                Point last = dm->CvtToScreen(p.pageNo, p.points[len(p.points) - 1]);
                Point end = isShift ? SnapLineEndpoint(last, pt) : pt;
                if (end != p.end) {
                    p.end = end;
                    ScheduleRepaint(win, 0);
                }
            }
            break;
        case AnnotPlacementKind::Text:
        case AnnotPlacementKind::FreeText:
        case AnnotPlacementKind::Stamp:
        case AnnotPlacementKind::Caret:
        case AnnotPlacementKind::FileAttachment: {
            bool previewMoved = HasPreview(p.kind) && pt != p.pos;
            p.pos = pt;
            if (previewMoved) {
                ScheduleRepaint(win, 0);
            }
            break;
        }
        default:
            break;
    }
    return true;
}
