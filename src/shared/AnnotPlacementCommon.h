/* Copyright 2026 the SumatraPDF project authors (see AUTHORS file).
   License: GPLv3 */

// --- shared by AnnotPlacementCommon.cpp and each app's AnnotPlacement.cpp ---

extern Kind kNotifPointAnnotationPlacement;
extern Kind kNotifLineAnnotationPlacement;
extern Kind kNotifPolyLineAnnotationPlacement;
extern Kind kNotifShapeAnnotationPlacement;
extern Kind kNotifInkAnnotationPlacement;
extern Kind kNotifHighlighterPlacement;
extern Kind kNotifEraserPlacement;
// how far from the cursor the eraser reaches, in screen pixels at 96 dpi
// (the default; the Eraser tool's Tool Properties strip can change it)
constexpr int kInkEraserRadiusPx = 10;
constexpr int kInkEraserRadiusMin = 4;
constexpr int kInkEraserRadiusMax = 24;
int InkEraserRadiusPx();
void SetInkEraserRadiusPx(int px);
// false = Split (default): erase only the part under the eraser disk
// true = Whole: a stroke the eraser touches is removed entirely
bool InkEraserWholeStroke();
void SetInkEraserWholeStroke(bool whole);
void FreeTextPlacementArgs(int cmdId, AnnotCreateArgs& args);
int FreeTextFontSize(const AnnotCreateArgs& args);
float FreeTextPadding(const AnnotCreateArgs& args);
float FreeTextPadding(int borderWidth);
float FreeTextWrappedHeight(int lines, int fontSize, int borderWidth);
Str FreeTextPlacementContent(const AnnotCreateArgs& args);
AnnotPlacementKind KindOf(MainWindow* win);
Kind NotifGroupForKind(AnnotPlacementKind kind);
int OrigCommandId(int cmdId);
bool IsPointPlacementKind(AnnotPlacementKind kind);
bool HasPreview(AnnotPlacementKind kind);
Str PlacementNotification(AnnotPlacementKind kind, bool circle, int cmdId);
void EndCurrentPlacement(MainWindow* win);
Point ShapePlacementEnd(const AnnotPlacement& p, DisplayModel* dm);
Rect ShapePlacementScreenRect(const AnnotPlacement& p, DisplayModel* dm);
float PxPerPagePt(DisplayModel* dm, int pageNo);
Rect PlacementPreviewScreenRect(DisplayModel* dm, int pageNo, Point pt, PointF pagePt, RectF pageRect);
Rect FreeTextPlacementScreenRect(MainWindow* win, DisplayModel* dm);
float FreeTextScale(DisplayModel* dm, Annotation* annot);

bool CommitShapePlacement(MainWindow* win);
bool PlacePointAnnotationAt(MainWindow* win, Point pt);

// implemented by each app
void CommitPlacementCommand(MainWindow* win, Point pt);
void SetPlacementCursor(MainWindow* win);

// Free text is placed like a stamp: a preview box the size of the annotation
// follows the cursor and a click creates it there. MuPDF lays free text out
// with padding = 2 * border width, a 1.2 * font size line height and a
// 0.8 * font size baseline (pdf_write_free_text_appearance), so a box that
// fits one line of the placeholder text is that tall.
constexpr float kFreeTextLineHeight = 1.2f;

// MuPDF's default stamp is {12,12,12+190,12+50}; caret is {12,12,12+18,12+15}
// with the caret mark at the middle of the left edge; file attachment is
// {12,12,12+16,12+16}.
constexpr float kStampAnnotDefaultDx = 190.f;

bool AppendInkPoint(MainWindow* win, DisplayModel* dm, Point pt);

// Keep a just-committed ink stroke painted over the page until the page bitmap
// has been re-rendered with the annotation in it. Without it the live preview
// is dropped the instant the pen lifts and the stroke blinks out until MuPDF
// finishes painting the page again (a visible flash on a slow CPU).
void AnnotationPlacementKeepInkVisible(MainWindow* win);
// the page was just painted from a fresh (not out-of-date) bitmap: the
// annotations are in it, so the pending overlay strokes for it can go. Only a
// stroke whose commit generation is at or below paintedGen (the lowest
// inkCommitGen of the page bitmaps painted in this frame) is dropped: a bitmap
// rendered before the stroke was committed must never clear it. Returns true
// when no pending stroke is left for this page.
bool AnnotationPlacementPendingInkRendered(MainWindow* win, DisplayModel* dm, int pageNo, int paintedGen);
// a placement-committed ink annotation has reached the engine (called right
// before RerenderTabPage): bumps the render cache's ink generation and stamps
// the newest unassigned pending stroke with it so only a bitmap rendered after
// this point can clear its overlay copy
void AnnotationPlacementInkCommitted(MainWindow* win, DisplayModel* dm, int pageNo);
int AnnotationPlacementPendingInkCount(MainWindow* win, DisplayModel* dm);
bool AnnotationPlacementPendingInkAt(MainWindow* win, DisplayModel* dm, int idx, int& pageNo, bool& highlight,
                                     Vec<PointF>& points, Vec<int>& strokeCounts, Color& color, int& borderWidth);
// the mouse capture went away mid-stroke (another window took it, the button
// up was lost): close the stroke cleanly instead of waiting for an up that
// may never come. Returns true if there was a drag under way.
bool AnnotationPlacementOnCaptureLost(MainWindow* win);

// Hold the pen this still for this long at the end of an ink stroke and it
// snaps to the shape it resembles (from the SumatraPDF+ fork)
constexpr int kInkHoldSlackPx = 4;
constexpr int kInkHoldMs = 550;
bool InkSnapOutline(MainWindow* win, DisplayModel* dm, Vec<Point>& out, bool& closed);
// implemented by each app: (re)start the hold countdown
void PlacementArmInkHoldTimer(MainWindow* win);

// implemented by each app: what placement asks of the window system
void PlacementFocusFrame(MainWindow* win);
void PlacementHideHover(MainWindow* win);
void PlacementCaptureMouse(MainWindow* win);
void PlacementReleaseMouse(MainWindow* win);
void ReleasePlacementCapture(MainWindow* win);
bool PlacementDumpCursor(MainWindow* win, AnnotPlacementKind kind, bool active);
void RestoreCanvasCursor(MainWindow* win);
void PlacementRunCreateCmd(MainWindow* win, int cmdId, Point pt);
// orig's Canvas.cpp, ng's gui/DocCanvas.cpp
bool IsDragDistance(int x1, int x2, int y1, int y2);

TempStr PointPlacementDumpLineTemp(MainWindow* win, AnnotPlacementKind kind, Str key, bool svgCursor);
TempStr EraserPlacementDumpLineTemp(MainWindow* win);

constexpr float kStampAnnotDefaultDy = 50.f;

constexpr float kCaretAnnotDefaultDx = 18.f;

constexpr float kCaretAnnotDefaultDy = 15.f;

constexpr float kFileAttachmentAnnotDefaultDx = 16.f;

constexpr float kFileAttachmentAnnotDefaultDy = 16.f;

// 40% yellow, when Annotations.InkColor is not a color. How translucent a
// stroke is comes from its color's alpha.
constexpr Color kInkDefaultColor = 0x6600ffff;

// MeasureString already includes generous side bearings; a little more keeps
// MuPDF from wrapping the text we previewed on a single line
constexpr float kFreeTextWidthSlack = 1.02f;
