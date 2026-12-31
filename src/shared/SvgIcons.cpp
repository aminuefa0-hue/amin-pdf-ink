/* Tabler icon source links updated from master/icons to main/icons/outline
   after https://github.com/tabler/tabler-icons/commit/143d38918613a3e13998713fe7aaa1f246df3e6e
 */

/* Copyright 2022 the SumatraPDF project authors (see AUTHORS file).
   License: Simplified BSD (see COPYING.BSD) */

#include "base/Base.h"
#if !defined(SUMATRA_NG)
#include "base/Pixmap.h"

extern "C" {
#include <mupdf/fitz.h>
}

#include "ImageReader.h"
#include "EmbeddedResources.h"
#include "Theme.h"
#endif
#include "SvgIcons.h"

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/folder.svg
const char* gIconFileOpen =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M5 4h4l3 3h7a2 2 0 0 1 2 2v8a2 2 0 0 1 -2 2h-14a2 2 0 0 1 -2 -2v-11a2 2 0 0 1 2 -2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/printer.svg
const char* gIconPrint =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M17 17h2a2 2 0 0 0 2 -2v-4a2 2 0 0 0 -2 -2h-14a2 2 0 0 0 -2 2v4a2 2 0 0 0 2 2h2" />
  <path d="M17 9v-4a2 2 0 0 0 -2 -2h-6a2 2 0 0 0 -2 2v4" />
  <rect x="7" y="13" width="10" height="8" rx="2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-left.svg
const char* gIconPagePrev =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <line x1="5" y1="12" x2="19" y2="12" />
  <line x1="5" y1="12" x2="11" y2="18" />
  <line x1="5" y1="12" x2="11" y2="6" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-right.svg
const char* gIconPageNext =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <line x1="5" y1="12" x2="19" y2="12" />
  <line x1="13" y1="18" x2="19" y2="12" />
  <line x1="13" y1="6" x2="19" y2="12" />
</svg>)";

// A raised tab distinguishes these from the page and history arrows.
const char* gIconTabPrev =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M2 7h3l2-4h10l2 4h3v12a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2z"/>
  <path d="M14 9l-4 4 4 4" stroke-width="1.75"/>
</svg>)";

const char* gIconTabList =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M2 7h3l2-4h10l2 4h3v12a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2z"/>
  <path d="M7 10h10M7 13h10M7 16h10" stroke-width="1.5"/>
</svg>)";

const char* gIconTabOverview =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M2 7h3l2-4h10l2 4h3v12a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2z"/>
  <path d="M6 10h5v7H6zM14 10h4v7h-4z" stroke-width="1.5"/>
</svg>)";

const char* gIconTabNext =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M2 7h3l2-4h10l2 4h3v12a2 2 0 0 1-2 2H4a2 2 0 0 1-2-2z"/>
  <path d="M10 9l4 4-4 4" stroke-width="1.75"/>
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-bar-to-left.svg
const char* gIconChapterPrev =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M10 12l10 0" />
  <path d="M10 12l4 4" />
  <path d="M10 12l4 -4" />
  <path d="M4 4l0 16" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-bar-to-right.svg
const char* gIconChapterNext =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M14 12l-10 0" />
  <path d="M14 12l-4 4" />
  <path d="M14 12l-4 -4" />
  <path d="M20 4l0 16" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/layout-rows.svg
const char* gIconLayoutContinuous =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="3" y="3" width="18" height="18" rx="2" />
  <line x1="3" y1="12" x2="21" y2="12" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/square.svg
const char* gIconLayoutSinglePage =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="4" y="4" width="16" height="16" rx="2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/letter-case.svg
const char* gIconMatchCase =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="18" cy="16" r="3" />
  <line x1="21" y1="13" x2="21" y2="19" />
  <path d="M3 19l5 -13l5 13" />
  <line x1="5" y1="14" x2="11" y2="14" />
</svg>)";

const char* gIconWildcards =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke="currentColor" stroke-width="2" fill="none" stroke-linecap="round"><path d="M12 4v16M5 8l14 8M5 16l14-8"/></svg>)";

// "match whole word": lowercase "ab" over an underline bracketed at both ends,
// suggesting a complete word delimited by word boundaries (like VS Code's
// whole-word toggle). Custom icon drawn in the tabler stroke style.
const char* gIconMatchWholeWord =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="7" cy="11" r="2.5" />
  <line x1="9.5" y1="8.5" x2="9.5" y2="13.5" />
  <line x1="14.5" y1="6" x2="14.5" y2="13.5" />
  <circle cx="17" cy="11" r="2.5" />
  <path d="M3 16v3h18v-3" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/zoom-in.svg
const char* gIconZoomIn =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="10" cy="10" r="7" />
  <line x1="7" y1="10" x2="13" y2="10" />
  <line x1="10" y1="7" x2="10" y2="13" />
  <line x1="21" y1="21" x2="15" y2="15" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/zoom-out.svg
const char* gIconZoomOut =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="10" cy="10" r="7" />
  <line x1="7" y1="10" x2="13" y2="10" />
  <line x1="21" y1="21" x2="15" y2="15" />
</svg>)";

// classic blue floppy disk (PDF Annotator style full-color tool icon)
const char* gIconSave =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M5.5 3 H15.5 L20.5 8 V19 A1.5 1.5 0 0 1 19 20.5 H5.5 A1.5 1.5 0 0 1 4 19 V4.5 A1.5 1.5 0 0 1 5.5 3 Z" fill="#2E6FB8" stroke="#FFFFFF" stroke-width="2.6" stroke-linejoin="round" />
  <path d="M5.5 3 H15.5 L20.5 8 V19 A1.5 1.5 0 0 1 19 20.5 H5.5 A1.5 1.5 0 0 1 4 19 V4.5 A1.5 1.5 0 0 1 5.5 3 Z" fill="none" stroke="#123C69" stroke-width="1.2" stroke-linejoin="round" />
  <rect x="7.5" y="3.6" width="8" height="5.2" rx="0.6" fill="#F2F7FC" stroke="#123C69" stroke-width="0.9" />
  <rect x="12.4" y="4.5" width="2.2" height="3.4" fill="#8FA6BF" stroke="none" />
  <rect x="7" y="12.4" width="10" height="8" rx="0.8" fill="#FFFFFF" stroke="#123C69" stroke-width="1.0" />
  <path d="M8.4 15 H15.6 M8.4 17.4 H13.6" stroke="#2E6FB8" stroke-width="0.9" stroke-linecap="round" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/file-plus.svg
// a document with a plus: saving the changes into a new PDF
const char* gIconSaveToNewFile =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M14 3v4a1 1 0 0 0 1 1h4" />
  <path d="M17 21h-10a2 2 0 0 1 -2 -2v-14a2 2 0 0 1 2 -2h7l5 5v11a2 2 0 0 1 -2 2z" />
  <line x1="12" y1="11" x2="12" y2="17" />
  <line x1="9" y1="14" x2="15" y2="14" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/rotate-2.svg - modified
const char* gIconRotateLeft =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M15 4.55a8 8 0 0 0 -6 14.9m0 -5.45v6h-6"/>
  <circle cx="18.37" cy="7.16" r="0.15"/>
  <circle cx="13" cy="19.94" r="0.15"/>
  <circle cx="16.84" cy="18.37" r="0.15"/>
  <circle cx="19.37" cy="15.1" r="0.15"/>
  <circle cx="19.94" cy="11" r="0.15"/>
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/rotate-clockwise-2.svg - modified
const char* gIconRotateRight =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M9 4.55a8 8 0 0 1 6 14.9m0 -5.45v6h6"/>
  <circle cx="5.63" cy="7.16" r="0.15"/>
  <circle cx="4.06" cy="11" r="0.15"/>
  <circle cx="4.63" cy="15.1" r="0.15"/>
  <circle cx="7.16" cy="18.37" r="0.15"/>
  <circle cx="11" cy="19.94" r="0.15"/>
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/copy.svg
const char* gIconCopy =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M16 8v-2a2 2 0 0 0 -2 -2h-8a2 2 0 0 0 -2 2v8a2 2 0 0 0 2 2h2" />
  <rect x="8" y="8" width="12" height="12" rx="2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/language.svg
const char* gIconTranslate =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4 5h7" />
  <path d="M9 3v2c0 4.418 -2.239 8 -5 8" />
  <path d="M5 9c0 2.144 2.952 3.908 6.7 4" />
  <path d="M12 20l4 -9l4 9" />
  <path d="M19.1 18h-6.2" />
</svg>)";

const char* gIconOcr =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M8 3H5a2 2 0 0 0-2 2v3m13-5h3a2 2 0 0 1 2 2v3M3 16v3a2 2 0 0 0 2 2h3m8 0h3a2 2 0 0 0 2-2v-3" />
  <path d="M7 8h10M7 12h10M7 16h6" />
</svg>)";

const char* gIconSpeak =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M15 8a5 5 0 0 1 0 8" />
  <path d="M17.7 5a9 9 0 0 1 0 14" />
  <path d="M6 15h-2a1 1 0 0 1 -1 -1v-4a1 1 0 0 1 1 -1h2l3.5 -4.5a.8 .8 0 0 1 1.5 .5v14a.8 .8 0 0 1 -1.5 .5l-3.5 -4.5" />
</svg>)";

// tabler player-pause
const char* gIconPauseSpeaking =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M6 5v14" />
  <path d="M18 5v14" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-back-up.svg
const char* gIconNavigateBack =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M9 14l-4 -4l4 -4" />
  <path d="M5 10h11a4 4 0 1 1 0 8h-1" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-forward-up.svg
const char* gIconNavigateForward =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M15 14l4 -4l-4 -4" />
  <path d="M19 10h-11a4 4 0 1 0 0 8h1" />
</svg>)";

// undo / redo: bold curved blue arrows with filled heads
const char* gIconUndo =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M9.5 14 L3.5 9 L9.5 4" fill="none" stroke="#FFFFFF" stroke-width="4.4" stroke-linecap="round" stroke-linejoin="round" />
  <path d="M4.5 9 H13.5 A5.2 5.2 0 0 1 13.5 19.4 H8" fill="none" stroke="#FFFFFF" stroke-width="4.4" stroke-linecap="round" />
  <path d="M9.5 14 L3.5 9 L9.5 4" fill="none" stroke="#1F6FB2" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" />
  <path d="M4.5 9 H13.5 A5.2 5.2 0 0 1 13.5 19.4 H8" fill="none" stroke="#2E86DE" stroke-width="2.4" stroke-linecap="round" />
</svg>)";

const char* gIconRedo =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M14.5 14 L20.5 9 L14.5 4" fill="none" stroke="#FFFFFF" stroke-width="4.4" stroke-linecap="round" stroke-linejoin="round" />
  <path d="M19.5 9 H10.5 A5.2 5.2 0 0 0 10.5 19.4 H16" fill="none" stroke="#FFFFFF" stroke-width="4.4" stroke-linecap="round" />
  <path d="M14.5 14 L20.5 9 L14.5 4" fill="none" stroke="#1F6FB2" stroke-width="2.4" stroke-linecap="round" stroke-linejoin="round" />
  <path d="M19.5 9 H10.5 A5.2 5.2 0 0 0 10.5 19.4 H16" fill="none" stroke="#2E86DE" stroke-width="2.4" stroke-linecap="round" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/message-chatbot.svg
const char* gIconAIChat =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M18 4a3 3 0 0 1 3 3v8a3 3 0 0 1 -3 3h-5l-5 3v-3h-2a3 3 0 0 1 -3 -3v-8a3 3 0 0 1 3 -3h12z" />
  <path d="M9.5 9h.01" />
  <path d="M14.5 9h.01" />
  <path d="M9.5 13a3.5 3.5 0 0 0 5 0" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/search.svg
const char* gIconSearch =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="10" cy="10" r="7" />
  <line x1="21" y1="21" x2="15" y2="15" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/list-search.svg
const char* gIconFindAnnotation =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <circle cx="15" cy="14" r="4" />
  <line x1="18" y1="17" x2="21" y2="20" />
  <line x1="3" y1="6" x2="20" y2="6" />
  <line x1="3" y1="12" x2="8" y2="12" />
  <line x1="3" y1="18" x2="8" y2="18" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/chevron-up.svg
const char* gIconChevronUp =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <polyline points="6 15 12 9 18 15" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/chevron-down.svg
const char* gIconChevronDown =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <polyline points="6 9 12 15 18 9" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/x.svg
const char* gIconClose =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <line x1="18" y1="6" x2="6" y2="18" />
  <line x1="6" y1="6" x2="18" y2="18" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/pin.svg
// tabler arrows-diagonal: expand the compact find bar into a floating window
const char* gIconArrowsDiagonal =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M16 4l4 0l0 4" />
  <path d="M14 10l6 -6" />
  <path d="M8 20l-4 0l0 -4" />
  <path d="M4 20l6 -6" />
</svg>)";

// tabler arrows-diagonal-minimize-2: dock the floating window back to the bar
const char* gIconArrowsDiagonalMinimize =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M18 10l-4 0l0 -4" />
  <path d="M20 4l-6 6" />
  <path d="M6 14l4 0l0 4" />
  <path d="M10 14l-6 6" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/list.svg
const char* gIconHomeList =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <line x1="9" y1="6" x2="20" y2="6" />
  <line x1="9" y1="12" x2="20" y2="12" />
  <line x1="9" y1="18" x2="20" y2="18" />
  <line x1="5" y1="6" x2="5" y2="6.01" />
  <line x1="5" y1="12" x2="5" y2="12.01" />
  <line x1="5" y1="18" x2="5" y2="18.01" />
</svg>)";

const char* gIconSidebar =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="3" y="4" width="18" height="16" rx="2" />
  <path d="M9 4v16m-4-12h2m-2 4h2m-2 4h2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/bookmark.svg
const char* gIconSidebarBookmarks =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M18 7v14l-6 -4l-6 4v-14a4 4 0 0 1 4 -4h4a4 4 0 0 1 4 4z" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/star.svg
const char* gIconSidebarFavorites =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 17.75l-6.172 3.245l1.179 -6.873l-5 -4.867l6.9 -1l3.086 -6.253l3.086 6.253l6.9 1l-5 4.867l1.179 6.873z" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/layout-grid.svg
const char* gIconHomeThumbnails =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="4" y="4" width="6" height="6" rx="1" />
  <rect x="14" y="4" width="6" height="6" rx="1" />
  <rect x="4" y="14" width="6" height="6" rx="1" />
  <rect x="14" y="14" width="6" height="6" rx="1" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/pin.svg
const char* gIconSigCheck =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="3" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M5 12l5 5L20 6" />
</svg>)";

const char* gIconSigValid =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 12m-9 0a9 9 0 1 0 18 0a9 9 0 1 0 -18 0" />
  <path d="M9 12l2 2l4 -4" />
</svg>)";

const char* gIconSigProblem =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 9v4" />
  <path d="M10.363 3.591l-8.106 13.534a1.914 1.914 0 0 0 1.636 2.871h16.214a1.914 1.914 0 0 0 1.636 -2.87l-8.106 -13.536a1.914 1.914 0 0 0 -3.274 0z" />
  <path d="M12 16h.01" />
</svg>)";

const char* gIconSigInvalid =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 12m-9 0a9 9 0 1 0 18 0a9 9 0 1 0 -18 0" />
  <path d="M10 10l4 4m0 -4l-4 4" />
</svg>)";

const char* gIconSidebarSignatures =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M3 17c3.333 -3.333 5 -6 5 -8c0 -3 -1 -3 -2 -3s-2.032 1.085 -2 3c.034 2.048 1.658 4.877 2.5 6c1.5 2 2.5 2.5 3.5 1l2 -3c.333 2.667 1.333 4 3 4c.53 0 2.639 -2 3 -2c.517 0 1.517 .667 3 2" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/stack-2.svg
const char* gIconSidebarLayers =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 4l-8 4l8 4l8 -4l-8 -4" />
  <path d="M4 12l8 4l8 -4" />
  <path d="M4 16l8 4l8 -4" />
</svg>)";

const char* gIconPin =
    R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M14 3l7 7-2 2-1-1-5 5v4l-9-9h4l5-5-1-1zM8.5 15.5L3 21" />
</svg>)";

const char* gIconPinFilled =
    R"(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 24 24" stroke-width="2" stroke="currentColor" fill="currentColor" stroke-linecap="round" stroke-linejoin="round">
  <path d="M14 3l7 7-2 2-1-1-5 5v4l-9-9h4l5-5-1-1zM8.5 15.5L3 21" />
</svg>)";

// tabler "eye"
const char* gIconEye =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M10 12a2 2 0 1 0 4 0a2 2 0 0 0 -4 0" />
  <path d="M21 12c-2.4 4 -5.4 6 -9 6c-3.6 0 -6.6 -2 -9 -6c2.4 -4 5.4 -6 9 -6c3.6 0 6.6 2 9 6" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/settings.svg
const char* gIconSettings =
    R"(<svg xmlns="http://www.w3.org/2000/svg" fill="none" viewBox="0 0 24 24">
  <path stroke="currentColor" d="M10.3 4.3c.5-1.7 3-1.7 3.4 0a1.7 1.7 0 0 0 2.5 1c1.6-.9 3.4 1 2.4 2.5a1.7 1.7 0 0 0 1 2.5c1.8.5 1.8 3 0 3.4a1.7 1.7 0 0 0-1 2.5c1 1.6-.8 3.4-2.4 2.4a1.7 1.7 0 0 0-2.5 1c-.5 1.8-3 1.8-3.4 0a1.7 1.7 0 0 0-2.5-1c-1.6 1-3.4-.8-2.4-2.4a1.7 1.7 0 0 0-1-2.5c-1.8-.5-1.8-3 0-3.4a1.7 1.7 0 0 0 1-2.5c-1-1.6.8-3.4 2.4-2.4 1 .6 2.2 0 2.5-1.2M9 12a3 3 0 1 0 6 0 3 3 0 0 0-6 0"/>
</svg>)";

// tabler "list-details"
const char* gIconListDetails =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M13 5h8" />
  <path d="M13 9h5" />
  <path d="M13 15h8" />
  <path d="M13 19h5" />
  <path d="M3 4m0 1a1 1 0 0 1 1 -1h4a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1z" />
  <path d="M3 14m0 1a1 1 0 0 1 1 -1h4a1 1 0 0 1 1 1v4a1 1 0 0 1 -1 1h-4a1 1 0 0 1 -1 -1z" />
</svg>)";

// tabler "current-location"
const char* gIconCurrentLocation =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 12m-3 0a3 3 0 1 0 6 0a3 3 0 1 0 -6 0" />
  <path d="M12 12m-8 0a8 8 0 1 0 16 0a8 8 0 1 0 -16 0" />
  <path d="M12 2l0 2" />
  <path d="M12 20l0 2" />
  <path d="M20 12l2 0" />
  <path d="M2 12l2 0" />
</svg>)";

// tabler "help-circle"
const char* gIconHelpCircle =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 12m-9 0a9 9 0 1 0 18 0a9 9 0 1 0 -18 0" />
  <path d="M12 17l0 .01" />
  <path d="M12 13.5a1.5 1.5 0 0 1 1 -1.5a2.6 2.6 0 1 0 -3 -4" />
</svg>)";

// PDF annotation tools, drawn in the same 24px stroke style as the toolbar's
// Tabler icons.
const char* gIconEditAnnotations =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4 20h4l11 -11a2.8 2.8 0 0 0 -4 -4l-11 11v4" />
  <path d="M13.5 6.5l4 4" />
</svg>)";

const char* gIconAnnotHighlight =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4 17l4 3l10 -12a2.8 2.8 0 0 0 -4 -4l-10 13" />
  <path d="M12.5 6l4 3.5" />
  <path d="M3 21h18" />
</svg>)";

const char* gIconAnnotHighlightBrush =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M15 3l6 6l-9 9h-6l-3 -3z" />
  <path d="M12 6l6 6" />
  <rect x="3" y="20" width="18" height="3" rx="1" fill="currentColor" stroke="none" />
</svg>)";

const char* gIconAnnotUnderline =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M6 4v7a6 6 0 0 0 12 0v-7" />
  <path d="M4 21h16" />
</svg>)";

const char* gIconAnnotSquiggly =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M6 3v7a6 6 0 0 0 12 0v-7" />
  <path d="M3 20c1.5 -3 3 3 4.5 0s3 3 4.5 0s3 3 4.5 0s3 3 4.5 0" />
</svg>)";

const char* gIconAnnotStrikeOut =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M16 6.5a5 3 0 0 0 -4 -1.5c-2.2 0 -4 1.1 -4 2.7c0 1.2 .9 2 2.8 2.6" />
  <path d="M13 13.2c2 .5 3 1.3 3 2.7c0 1.8 -1.8 3.1 -4.2 3.1a6 4 0 0 1 -4.8 -2" />
  <path d="M4 12h16" />
</svg>)";

// Note: a classic yellow sticky note with a folded corner and text lines
const char* gIconAnnotText =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M4 4 H20 V14.5 L14.5 20 H4 Z" fill="#FFD84D" stroke="#8A6400" stroke-width="1.4" stroke-linejoin="round" />
  <path d="M14.5 20 V14.5 H20 Z" fill="#E3A800" stroke="#8A6400" stroke-width="1.2" stroke-linejoin="round" />
  <path d="M7.3 8.6 H16.7 M7.3 12.2 H13.2" stroke="#7A5B00" stroke-width="1.3" stroke-linecap="round" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/message.svg
// a speech bubble: a highlight with a comment
const char* gIconAnnotComment =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M8 9h8" />
  <path d="M8 13h6" />
  <path d="M18 4a3 3 0 0 1 3 3v8a3 3 0 0 1 -3 3h-5l-5 3v-3h-2a3 3 0 0 1 -3 -3v-8a3 3 0 0 1 3 -3h12z" />
</svg>)";

// Text: a bold navy T
const char* gIconAnnotFreeText =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M4 4.5 H20 V8.2 H14.5 V19.5 H9.5 V8.2 H4 Z" fill="#1F4E79" stroke="#FFFFFF" stroke-width="2.0" stroke-linejoin="round" />
  <path d="M4 4.5 H20 V8.2 H14.5 V19.5 H9.5 V8.2 H4 Z" fill="none" stroke="#123654" stroke-width="0.9" stroke-linejoin="round" />
  <path d="M11.3 9.6 V18.4" stroke="#7FA8D9" stroke-width="1.0" stroke-linecap="round" />
</svg>)";

// Line / Rect / Circle: crisp colored geometry icons
const char* gIconAnnotLine =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <line x1="5.5" y1="18.5" x2="18.5" y2="5.5" stroke="#FFFFFF" stroke-width="4.2" stroke-linecap="round" />
  <line x1="5.5" y1="18.5" x2="18.5" y2="5.5" stroke="#1F6FB2" stroke-width="2.2" stroke-linecap="round" />
  <circle cx="5.5" cy="18.5" r="2.7" fill="#E05A4E" stroke="#FFFFFF" stroke-width="1.2" />
  <circle cx="18.5" cy="5.5" r="2.7" fill="#F2A03D" stroke="#FFFFFF" stroke-width="1.2" />
</svg>)";

const char* gIconAnnotSquare =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <rect x="4" y="4.5" width="16" height="15" rx="1.6" fill="#D7E8FA" stroke="#FFFFFF" stroke-width="3.2" />
  <rect x="4" y="4.5" width="16" height="15" rx="1.6" fill="none" stroke="#1F4E79" stroke-width="1.8" />
  <circle cx="4" cy="4.5" r="2.0" fill="#F2A03D" stroke="#FFFFFF" stroke-width="0.9" />
</svg>)";

const char* gIconAnnotCircle =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <circle cx="12" cy="12" r="8.2" fill="#D7E8FA" stroke="#FFFFFF" stroke-width="3.2" />
  <circle cx="12" cy="12" r="8.2" fill="none" stroke="#1F4E79" stroke-width="1.8" />
  <circle cx="12" cy="12" r="4.4" fill="none" stroke="#7FA8D9" stroke-width="1.1" />
</svg>)";

const char* gIconAnnotPolygon =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 3l8 6l-3 10h-10l-3 -10z" />
  <circle cx="12" cy="3" r="1" />
  <circle cx="20" cy="9" r="1" />
  <circle cx="17" cy="19" r="1" />
  <circle cx="7" cy="19" r="1" />
  <circle cx="4" cy="9" r="1" />
</svg>)";

const char* gIconAnnotPolyLine =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4 18l5 -11l5 9l6 -10" />
  <circle cx="4" cy="18" r="1.2" />
  <circle cx="9" cy="7" r="1.2" />
  <circle cx="14" cy="16" r="1.2" />
  <circle cx="20" cy="6" r="1.2" />
</svg>)";

// Marker: angled neon highlighter body (yellow/amber) with a chisel tip
const char* gIconInkMarker =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M15 2 L20 7 L11 16 L6 11 Z" fill="#F5B400" stroke="#7A5200" stroke-width="1.2" stroke-linejoin="round" />
  <path d="M15.8 3.4 L18.6 6.2" stroke="#FFE066" stroke-width="1.2" stroke-linecap="round" />
  <path d="M6 11 L11 16 L7.4 19.6 L3.4 15.6 Z" fill="#FFE45C" stroke="#7A5200" stroke-width="1.1" stroke-linejoin="round" />
  <path d="M4.2 21.2 H19.8" stroke="#FFD84D" stroke-width="2.2" stroke-linecap="round" />
</svg>)";
// Pen: angled blue/slate barrel with a shiny silver ferrule and dark nib
const char* gIconAnnotInk =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M16.7 2.2 L20.3 5.8 L12.3 13.8 L8.7 10.2 Z" fill="#3B6FB6" stroke="#FFFFFF" stroke-width="2.6" stroke-linejoin="round" />
  <path d="M16.7 2.2 L20.3 5.8 L12.3 13.8 L8.7 10.2 Z" fill="#3B6FB6" stroke="#16365C" stroke-width="1.2" stroke-linejoin="round" />
  <path d="M15.4 4.4 L17.9 6.9" stroke="#9CC3F0" stroke-width="1.0" stroke-linecap="round" />
  <path d="M8.7 10.2 L12.3 13.8 L9.8 16.3 L6.2 12.7 Z" fill="#CBD5E1" stroke="#FFFFFF" stroke-width="2.0" stroke-linejoin="round" />
  <path d="M8.7 10.2 L12.3 13.8 L9.8 16.3 L6.2 12.7 Z" fill="#CBD5E1" stroke="#5B6B7C" stroke-width="1.1" stroke-linejoin="round" />
  <path d="M6.2 12.7 L9.8 16.3 L4.5 19.4 Z" fill="#1F3A5F" stroke="#FFFFFF" stroke-width="1.8" stroke-linejoin="round" />
  <path d="M6.2 12.7 L9.8 16.3 L4.5 19.4 Z" fill="#1F3A5F" stroke="#16365C" stroke-width="0.9" stroke-linejoin="round" />
</svg>)";

const char* gIconAnnotRedact =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="4" y="5" width="16" height="14" rx="1" />
  <rect x="7" y="9" width="10" height="6" fill="currentColor" stroke="none" />
</svg>)";

const char* gIconApplyRedactions =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <rect x="4" y="5" width="16" height="14" rx="1" />
  <path d="M8 12l3 3l5 -6" />
</svg>)";

const char* gIconAnnotStamp =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M8 14c1 -2 1.5 -3.5 1.5 -6a2.5 2.5 0 0 1 5 0c0 2.5 .5 4 1.5 6" />
  <path d="M6 14h12a2 2 0 0 1 2 2v2h-16v-2a2 2 0 0 1 2 -2" />
  <path d="M5 21h14" />
</svg>)";

const char* gIconAnnotCaret =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4 17l8 -10l8 10" />
  <path d="M8 17l4 -5l4 5" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/paperclip.svg
const char* gIconAnnotFileAttachment =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M15 7l-6.5 6.5a1.5 1.5 0 0 0 3 3l6.5 -6.5a3 3 0 0 0 -6 -6l-6.5 6.5a4.5 4.5 0 0 0 9 9l6.5 -6.5" />
</svg>)";

// Eraser: classic two-tone pink + blue block eraser with a bevel highlight
const char* gIconInkEraser =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24">
  <path d="M3.5 10.5 L3.5 15.5 A1.5 1.5 0 0 0 5 17 L10.5 17 L10.5 9.5 L4.5 9.5 A1 1 0 0 0 3.5 10.5 Z" fill="#F27D95" stroke="#FFFFFF" stroke-width="2.4" stroke-linejoin="round" />
  <path d="M10.5 9.5 L19 9.5 A1.5 1.5 0 0 1 20.5 11 L20.5 15.5 A1.5 1.5 0 0 1 19 17 L10.5 17 Z" fill="#4A90D9" stroke="#FFFFFF" stroke-width="2.4" stroke-linejoin="round" />
  <path d="M3.5 10.5 L3.5 15.5 A1.5 1.5 0 0 0 5 17 L10.5 17 L10.5 9.5 L4.5 9.5 A1 1 0 0 0 3.5 10.5 Z" fill="#F27D95" stroke="#7E2F40" stroke-width="1.2" stroke-linejoin="round" />
  <path d="M10.5 9.5 L19 9.5 A1.5 1.5 0 0 1 20.5 11 L20.5 15.5 A1.5 1.5 0 0 1 19 17 L10.5 17 Z" fill="#4A90D9" stroke="#1F4E79" stroke-width="1.2" stroke-linejoin="round" />
  <path d="M4.8 11.2 H19.2" stroke="#FFFFFF" stroke-width="1.0" stroke-linecap="round" />
  <path d="M10.5 10.2 V16.4" stroke="#FFFFFF" stroke-width="0.9" stroke-linecap="round" />
</svg>)";

// revision cloud borders: a rectangle scalloped small and large
const char* gIconCloudSmall =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4.5 7a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 2.5 0a1.25 1.25 0 0 1 0 2.5a1.25 1.25 0 0 1 0 2.5a1.25 1.25 0 0 1 0 2.5a1.25 1.25 0 0 1 0 2.5a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 -2.5 0a1.25 1.25 0 0 1 0 -2.5a1.25 1.25 0 0 1 0 -2.5a1.25 1.25 0 0 1 0 -2.5a1.25 1.25 0 0 1 0 -2.5z" />
</svg>)";

const char* gIconCloudLarge =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M4.5 7a2.5 2.5 0 0 1 5 0a2.5 2.5 0 0 1 5 0a2.5 2.5 0 0 1 5 0a2.5 2.5 0 0 1 0 5a2.5 2.5 0 0 1 0 5a2.5 2.5 0 0 1 -5 0a2.5 2.5 0 0 1 -5 0a2.5 2.5 0 0 1 -5 0a2.5 2.5 0 0 1 0 -5a2.5 2.5 0 0 1 0 -5z" />
</svg>)";

const char* gIconTrash =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <line x1="4" y1="7" x2="20" y2="7" />
  <line x1="10" y1="11" x2="10" y2="17" />
  <line x1="14" y1="11" x2="14" y2="17" />
  <path d="M5 7l1 12a2 2 0 0 0 2 2h8a2 2 0 0 0 2 -2l1 -12" />
  <path d="M9 7v-3a1 1 0 0 1 1 -1h4a1 1 0 0 1 1 1v3" />
</svg>)";

#if !defined(SUMATRA_NG)
// A custom ToolbarSvgIcon comes from the settings file, so it can be malformed:
// a typo, or the file caught half-written by the settings watcher while the user
// is editing it. mupdf signals that by throwing, and an uncaught mupdf exception
// aborts the whole process, so everything here has to be inside fz_try.
static fz_pixmap* RenderSvgToFzPixmap(fz_context* ctx, Str svgData, int dx, int dy, Color fgCol) {
    TempStr strokeCol = SerializeColorTemp(fgCol);
    TempStr svg = str::ReplaceTemp(svgData, StrL("currentColor"), strokeCol);

    fz_buffer* buf = nullptr;
    fz_display_list* list = nullptr;
    fz_device* dev = nullptr;
    fz_pixmap* pixmap = nullptr;
    fz_var(buf);
    fz_var(list);
    fz_var(dev);
    fz_var(pixmap);
    fz_try(ctx) {
        buf = fz_new_buffer_from_copied_data(ctx, (u8*)svg.s, svg.len);
        float svgWidth = 0;
        float svgHeight = 0;
        list = fz_new_display_list_from_svg(ctx, buf, nullptr, nullptr, &svgWidth, &svgHeight);
        if (svgWidth <= 0.f || svgHeight <= 0.f) {
            fz_throw(ctx, FZ_ERROR_GENERIC, "empty svg");
        }
        pixmap = fz_new_pixmap_with_bbox(ctx, fz_device_rgb(ctx), fz_make_irect(0, 0, dx, dy), nullptr, 1);
        fz_clear_pixmap(ctx, pixmap);
        dev = fz_new_draw_device(ctx, fz_scale((float)dx / svgWidth, (float)dy / svgHeight), pixmap);
        fz_run_display_list(ctx, list, dev, fz_identity, fz_infinite_rect, nullptr);
        fz_close_device(ctx, dev);
        fz_drop_device(ctx, dev);
        dev = nullptr;
    }
    fz_always(ctx) {
        fz_drop_device(ctx, dev);
        fz_drop_display_list(ctx, list);
        fz_drop_buffer(ctx, buf);
    }
    fz_catch(ctx) {
        fz_drop_pixmap(ctx, pixmap);
        fz_report_error(ctx);
        logf("GetCachedPixmapForSvg: rendering svg icon failed with: '%s'\n", Str(fz_caught_message(ctx)));
        return nullptr;
    }
    return pixmap;
}

static void BlitFzPixmapBgra(u8* dstSamples, ptrdiff_t dstStride, fz_pixmap* src) {
    int dx = src->w;
    int dy = src->h;
    int srcN = src->n;
    int srcAlpha = src->alpha;
    auto srcStride = src->stride;
    for (size_t y = 0; y < (size_t)dy; y++) {
        u8* s = src->samples + (srcStride * y);
        u8* d = dstSamples + (dstStride * y);
        for (int x = 0; x < dx; x++) {
            d[0] = s[2];
            d[1] = s[1];
            d[2] = s[0];
            d[3] = srcAlpha ? s[srcN - 1] : 0xff;
            d += 4;
            s += srcN;
        }
    }
}

// BGRA DIB, alpha-premultiplied, transparent where the SVG left the background.
static Pixmap* RenderSvgToPixmap(Str svgData, int dx, int dy, Color fgCol) {
    Pixmap* px = AllocPixmapDIB(dx, dy);
    if (!px) {
        return nullptr;
    }
    memset(px->data, 0, (size_t)px->stride * (size_t)dy);
    px->premultiplied = true;

    // an icon with a <text> needs a base14 font, which mupdf only gets from the
    // embedded archive; without the loader the render throws and the icon comes
    // out blank (#6186). EngineMupdf installs it too, but not until a document
    // is opened, long after the toolbar renders its icons.
    static fz_context* ctx = nullptr;
    if (!ctx) {
        InstallEmbeddedFontLoader();
        ctx = fz_new_context_windows();
    }
    fz_pixmap* pixmap = RenderSvgToFzPixmap(ctx, svgData, dx, dy, fgCol);
    if (pixmap) {
        BlitFzPixmapBgra(px->data, px->stride, pixmap);
        u8* row = px->data;
        for (int y = 0; y < dy; y++) {
            u8* d = row;
            for (int x = 0; x < dx; x++) {
                if (d[3] == 0) {
                    d[0] = d[1] = d[2] = 0;
                }
                d += 4;
            }
            row += px->stride;
        }
        fz_drop_pixmap(ctx, pixmap);
    }
    return px;
}

// Super-set of the old GetPixmapForIcon / SelToolbarIcon caches: keyed by
// SVG bytes (built-in gIcon* or a user-provided string), size, and colors.
struct SvgPixmapCacheEntry {
    SvgPixmapCacheEntry* next = nullptr;
    Str svg; // owned
    int dx = 0;
    int dy = 0;
    Color fg = 0;
    Pixmap* pixmap = nullptr; // owned

    ~SvgPixmapCacheEntry() {
        str::Free(svg);
        FreePixmap(pixmap);
    }
};

static SvgPixmapCacheEntry* gSvgPixmapCache = nullptr;

// Render `svg` at dx×dy in fg (theme text color if unset; bg is unused).
// The Pixmap belongs to the cache and stays valid until the app exits.
Pixmap* GetCachedPixmapForSvg(Str svg, int dx, int dy, Color fg, Color bg) {
    (void)bg;
    if (str::IsEmptyOrWhiteSpace(svg) || dx <= 0 || dy <= 0) {
        return nullptr;
    }
    if (fg == kColorUnset) {
        fg = ThemeWindowTextColor();
    }
    for (SvgPixmapCacheEntry* e = gSvgPixmapCache; e; e = e->next) {
        if (e->dx == dx && e->dy == dy && e->fg == fg && str::Eq(e->svg, svg)) {
            return e->pixmap;
        }
    }
    Pixmap* px = RenderSvgToPixmap(svg, dx, dy, fg);
    if (!px) {
        return nullptr;
    }
    auto* e = new SvgPixmapCacheEntry();
    e->svg = str::Dup(svg);
    e->dx = dx;
    e->dy = dy;
    e->fg = fg;
    e->pixmap = px;
    ListInsertFront(&gSvgPixmapCache, e);
    return px;
}

// Shutdown only. Toolbars, the home page and other VirtCtrls keep non-owning
// pointers to these pixmaps, so freeing entries while the app runs leaves them
// dangling until whatever re-binds them runs, and the next paint reads freed
// memory (crash 2026-09-07-13-07-95c3: the home page painted its view-mode icon
// after a theme change dropped the cache). A theme or DPI change needs no flush:
// size and colors are part of the key, so new entries are rendered and the stale
// ones are simply never looked up again.
void DestroySvgPixmapIconsCache() {
    ListDelete(gSvgPixmapCache);
    gSvgPixmapCache = nullptr;
}
#endif

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/arrow-up.svg
const char* gIconArrowUp =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M12 5l0 14" />
  <path d="M18 11l-6 -6" />
  <path d="M6 11l6 -6" />
</svg>)";

// https://github.com/tabler/tabler-icons/blob/main/icons/outline/home.svg
const char* gIconHome =
    R"(<svg xmlns="http://www.w3.org/2000/svg" width="24" height="24" viewBox="0 0 24 24" stroke-width="1" stroke="currentColor" fill="none" stroke-linecap="round" stroke-linejoin="round">
  <path d="M5 12l-2 0l9 -9l9 9l-2 0" />
  <path d="M5 12v7a2 2 0 0 0 2 2h10a2 2 0 0 0 2 -2v-7" />
  <path d="M9 21v-6a2 2 0 0 1 2 -2h2a2 2 0 0 1 2 2v6" />
</svg>)";
