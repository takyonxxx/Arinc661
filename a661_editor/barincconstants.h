#ifndef ARINCCONSTANTS_H
#define ARINCCONSTANTS_H
#include <QtCore>
#include <QString>

#define A661_DEAFULT "default"

//Boolean
#define A661_FALSE_TEXT "A661_FALSE"
#define A661_TRUE_TEXT  "A661_TRUE"

//Title
#define A661_EnableTitle_TEXT "A661_ENABLE"
#define A661_VisibleTitle_TEXT "A661_VISIBLE"
#define A661_StringTitle_TEXT "A661_STRING"
#define A661_Color_IndexTitle_TEXT "A661_COLOR_INDEX"
#define A661_Fill_IndexTitle_TEXT "A661_FILL_INDEX"
#define A661_StyleSetTitle_TEXT "A661_STYLE_SET"
#define A661_SelectedEntryTitle_TEXT "A661_SELECTED_ENTRY"
#define A661_OpeningdEntryTitle_TEXT "A661_OPENING_ENTRY"
#define A661_NumberOfEntriesTitle_TEXT "A661_NUMBER_OF_ENTRIES"
#define A661_StringArrayTitle_TEXT "A661_STRING_ARRAY"
#define A661_MaxStringLengthTitle_TEXT "_MAXSTRINGLENGTH"
#define A661_MaxNumberOfEntrisTitle_TEXT "_MAXNUMBER"
#define A661_StartAngleTitle_TEXT "_MAXNUMBER"
#define A661_EndAngleTitle_TEXT "A661_END_ANGLE"
#define A661_RadiusTitle_TEXT "A661_RADIUS"
#define A661_FontTitle_TEXT "A661_FONT"
#define A661_StyleSetTitle_TEXT "A661_STYLE_SET"

//Property
#define A661_ApplicationId_TEXT "ApplicationId"

#define A661_Name_TEXT "Name"
#define A661_Enable_TEXT "Enable"
#define A661_Visible_TEXT "Visible"
#define A661_WidgetIdent_TEXT "WidgetIdent"
#define A661_LayerId_TEXT "LayerId"
#define A661_ContextNumber_TEXT "ContextNumber"

#define A661_Height_TEXT "Height"
#define A661_Width_TEXT "Width"
#define A661_PosX_TEXT "PosX"
#define A661_PosY_TEXT "PosY"
#define A661_SizeX_TEXT "SizeX"
#define A661_SizeY_TEXT "SizeY"
#define A661_SelectingAreaWidth_TEXT "SelectingAreaWidth"
#define A661_SelectingAreaHeight_TEXT "SelectingAreaHeight"

#define A661_Roll_TEXT "Roll"
#define A661_Pitch_TEXT "Pitch"
#define A661_Yaw_TEXT "Yaw"
#define A661_SlipSkid_TEXT "SlipSkid"
#define A661_TurnRate_TEXT "TurnRate"
#define A661_DevH_TEXT "DevH"
#define A661_DevV_TEXT "DevV"
#define A661_Heading_TEXT "Heading"
#define A661_AirSpeed_TEXT "AirSpeed"
#define A661_MachNo_TEXT "MachNo"
#define A661_Altitude_TEXT "Altitude"
#define A661_Pressure_TEXT "Pressure"
#define A661_ClimbRate_TEXT "ClimbRate"
#define A661_HeadingBug_TEXT "HeadingBug"
#define A661_Course_TEXT "Course"
#define A661_Bearing_TEXT "Bearing"
#define A661_Distance_TEXT "Distance"
#define A661_AircraftLatitude_TEXT "AircraftLatitude"
#define A661_AircraftLongitude_TEXT "AircraftLongitude"
#define A661_AircraftOrientation_TEXT "AircraftOrientation"

#define A661_PosX2_TEXT "PosX2"
#define A661_PosY2_TEXT "PosY2"
#define A661_PosX3_TEXT "PosX3"
#define A661_PosY3_TEXT "PosY3"
#define A661_PosXStart_TEXT "PosXStart"
#define A661_PosYStart_TEXT "PosYStart"
#define A661_PosXEnd_TEXT "PosXEnd"
#define A661_PosYEnd_TEXT "PosYEnd"
#define A661_LabelString_TEXT "LabelString"
#define A661_String_TEXT "String"
#define A661_Font_TEXT "Font"
#define A661_Radius_TEXT "Radius"
#define A661_StartAngle_TEXT "StartAngle"
#define A661_EndAngle_TEXT "EndAngle"
#define A661_RotationAngle_TEXT "RotationAngle"
#define A661_EntryList_TEXT "EntryList"
#define A661_Vertices_TEXT "Vertices"
#define A661_LabelStringArray_TEXT "LabelStringArray"
#define A661_EnableArray_TEXT "EnableArray"
#define A661_EntryValidation_TEXT "EntryValidation"
#define A661_DefaultStyleText_TEXT "DefaultStyleText"
#define A661_SelectedEntry_TEXT "SelectedEntry"
#define A661_OpeningEntry_TEXT "OpeningEntry"
#define A661_ColorIndex_TEXT "ColorIndex"
#define A661_FillIndex_TEXT "FillIndex"
#define A661_Filled_TEXT "Filled"
#define A661_CheckButtonState_TEXT "CheckButtonState"
#define A661_Container_TEXT "container"
#define A661_Interactive_TEXT "interactive"
#define A661_Anonymous_TEXT "Anonymous"
#define A661_StyleSet_TEXT "StyleSet"
#define A661_NumberOfEntries_TEXT "NumberOfEntries"
#define A661_MaxStringLength_TEXT "MaxStringLength"
#define A661_MaxNumberOfEntries_TEXT "MaxNumberOfEntries"
#define A661_Halo_TEXT "Halo"
#define A661_ArrayProp_TEXT "arrayprop"
#define A661_StructProp_TEXT "structprop"

//Color
#define A661_ColorDEFAULT_INDEX "0"
#define A661_ColorBLACK_INDEX "1"
#define A661_ColorBLUE_INDEX "2"
#define A661_ColorDARKGREEN_INDEX "3"
#define A661_ColorGREEN_INDEX "4"
#define A661_ColorORANGE_INDEX "5"
#define A661_ColorRED_INDEX "6"
#define A661_ColorWHITE_INDEX "7"
#define A661_ColorYELLOW_INDEX "8"
#define A661_ColorTRANSPARENT_TEXT "background: transparent"
#define A661_DEFAULT_COLOR "black"
#define A661_DEFAULT_FILL_COLOR "lightgray"

//Check
#define A661_UNSELECTED_DEFAULT_TEXT "OFF"
#define A661_SELECTED_DEAFULT_TEXT "ON"
#define A661_UNSELECTED_TEXT "A661_UNSELECTED"
#define A661_SELECTED_TEXT "A661_SELECTED"
#define A661_CHECK_BUTTON_STATE_UNSELECTED_INDEX "0"
#define A661_CHECK_BUTTON_STATE_SELECTED_INDEX "1"

namespace A661Constants
{

enum class A661ConstantBoolean : bool
{
    // values
    A661_SELECTED = true,
    A661_UNSELECTED = false,
    A661_NOT_CLAMPED = false,
    A661_BOTH_CLAMPED = true
};

enum class A661Constant8Bit : int
{
    // Boolean
    A661_FALSE = 0x00,
    A661_TRUE  = 0x01,

    // Block Codes
    A661_BEGIN_LAYER_BLOCK  = 0xA0,
    A661_BEGIN_BLOCK        = 0xB0,
    A661_END_LAYER_BLOCK    = 0xC0,
    A661_END_BLOCK          = 0xD0,
    A661_DF_FOOTER          = 0xE0,
    A661_BEGIN_SYMBOL_BLOCK = 0xF0,
    A661_END_SYMBOL_BLOCK   = 0xF8,

    //Colors
    A661_ColorDEFAULT       = 0xFE,
    A661_ColorBLACK         = 0x0F,
    A661_ColorBLUE          = 0x10,
    A661_ColorDARKGREEN     = 0x0B,
    A661_ColorGREEN         = 0x00,
    A661_ColorORANGE        = 0x09,
    A661_ColorRED           = 0x04,
    A661_ColorWHITE         = 0x03,
    A661_ColorYELLOW        = 0x06,

    // Map items IDs
    A661_ITEM_STYLE                 = 0x20,
    A661_ITEM_SYNCHRONIZATION       = 0x51,
    A661_LEGEND_ANCHOR              = 0x22,
    A661_LEGEND                     = 0x21,
    A661_LEGEND_POP_UP              = 0x23,
    A661_LINE_START                 = 0x26,
    A661_LINE_START_INTERACTIVE     = 0xA6,
    A661_LINE_SEGMENT               = 0x25,
    A661_LINE_SEGMENT_INTERACTIVE   = 0xA5,
    A661_LINE_ARC                   = 0x24,
    A661_LINE_ARC_INTERACTIVE       = 0xA4,
    A661_SYMBOL_GENERIC             = 0x28,
    A661_SYMBOL_GENERIC_INTERACTIVE = 0xA8,
    A661_SYMBOL_TARGET              = 0x2D,
    A661_SYMBOL_CIRCLE              = 0x27,
    A661_SYMBOL_CIRCLE_INTERACTIVE  = 0xA7,
    A661_SYMBOL_ROTATED             = 0x29,
    A661_SYMBOL_ROTATED_INTERACTIVE = 0xA9,
    A661_SYMBOL_RUNWAY              = 0x2A,
    A661_SYMBOL_RUNWAY_INTERACTIVE  = 0xAA,
    A661_FILLED_POLY_START          = 0x2B,
    A661_SYMBOL_OVAL                = 0x2C,
    A661_SYMBOL_OVAL_INTERACTIVE    = 0xAC
};

enum class A661Constant16Bit : int
{
    A661_NULL                   = 0x0000,
    A661_DF_MAGIC_NUMBER        = 0xA661,    

    // Custom Widgets
    A661_USER_WIDGET_PFD                = 0xA900,
    A661_USER_WIDGET_NAV                = 0xA901,
    A661_USER_WIDGET_ADI                = 0xA902,    
    A661_USER_WIDGET_ALT                = 0xA903,
    A661_USER_WIDGET_ASI                = 0xA904,
    A661_USER_WIDGET_HSI                = 0xA905,
    A661_USER_WIDGET_TC                 = 0xA906,
    A661_USER_WIDGET_VSI                = 0xA907,

    // Widgets
    A661_PANEL                          = 0xA1F0,
    A661_TABBED_PANEL_GROUP             = 0xA330,
    A661_TABBED_PANEL                   = 0xA320,
    A661_BASIC_CONTAINER                = 0xA020,
    A661_SIZE_TO_FIT_CONTAINER          = 0xA4A0,
    A661_SHUFFLE_TO_FIT_CONTAINER       = 0xA4B0,
    A661_BLINKING_CONTAINER             = 0xA030,
    A661_MASK_CONTAINER                 = 0xA1C0,
    A661_TRANSLATION_CONTAINER          = 0xA360,
    A661_ROTATION_CONTAINER             = 0xA2D0,
    A661_MUTUALLY_EXCLUSIVE_CONTAINER   = 0xA400,
    A661_SCROLL_PANEL                   = 0xA300,
    A661_MENU_BAR                       = 0xA1D0,
    A661_POP_UP_PANEL                   = 0xA290,
    A661_POP_UP_MENU                    = 0xA270,
    A661_POP_UP_MENU_BUTTON             = 0xA280,
    A661_POP_UP_PANEL_BUTTON            = 0xA4E0,
    A661_COMBO_BOX                      = 0xA070,
    A661_COMBO_BOX_EDIT                 = 0xA0E0,
    A661_SCROLL_LIST                    = 0xA2F0,
    A661_PUSH_BUTTON                    = 0xA2A0,
    A661_PICTURE_PUSH_BUTTON            = 0xA240,
    A661_RADIO_BOX                      = 0xA2B0,
    A661_CHECK_BUTTON                   = 0xA050,
    A661_TOGGLE_BUTTON                  = 0xA340,
    A661_PICTURE_TOGGLE_BUTTON          = 0xA250,
    A661_SLIDER                         = 0xA440,
    A661_EDIT_BOX_TEXT                  = 0xA0D0,
    A661_EDIT_BOX_MASKED                = 0xA0A0,
    A661_EDIT_BOX_MULTILINE             = 0xA0B0,
    A661_EDIT_BOX_NUMERIC               = 0xA0C0,
    A661_EDIT_BOX_NUMERIC_BCD           = 0xA0C2,
    A661_ACTIVE_AREA                    = 0xA010,
    A661_CURSOR_POS_OVERLAY             = 0xA090,
    A661_CURSOR_OVER                    = 0xA480,
    A661_SYMBOL                         = 0xA310,
    A661_SYMBOL_ANIMATED                = 0xA450,
    A661_GP_LINE                        = 0xA120,
    A661_GP_LINE_POLAR                  = 0xA130,
    A661_GP_TRIANGLE                    = 0xA150,
    A661_GP_ARC_CIRCLE                  = 0xA0F0,
    A661_GP_CROWN                       = 0xA110,
    A661_GP_ARC_ELLIPSE                 = 0xA100,
    A661_GP_RECTANGLE                   = 0xA140,
    A661_LABEL                          = 0xA160,
    A661_LABEL_COMPLEX                  = 0xA170,
    A661_PICTURE                        = 0xA200,
    A661_PICTURE_ANIMATED               = 0xA210,
    A661_CONNECTOR                      = 0xA080,
    A661_DATA_CONNECTOR                 = 0xA088,
    A661_FOCUS_LINK                     = 0xA490,
    A661_BUFFER_FORMAT                  = 0xA040,
    A661_WATCHDOG_CONTAINER             = 0xA460,
    A661_MAPHORZ                        = 0xA1B0,
    A661_MAPHORZ_SOURCE                 = 0xA1A0,
    A661_MAPHORZ_ITEMLIST               = 0xA180,
    A661_MAP_LEGACY                     = 0xA190,
    A661_MAPVERT                        = 0xA1B2,
    A661_MAPVERT_SOURCE                 = 0xA1B4,
    A661_MAPVERT_ITEMLIST               = 0xA1B3,
    A661_MAP_GRID                       = 0xA178,
    A661_NUMERIC_READOUT                = 0xA406,
    A661_GP_POLYLINE                    = 0xA138,
    A661_BROADCAST_RECEIVER             = 0xA032,
    A661_DATA_SCALING_LONG              = 0xA2D8,
    A661_DATA_SCALING_ULONG             = 0xA2D9,
    A661_DATA_SCALING_FR180             = 0xA2E0,
    A661_MAPHORZ_PANEL                  = 0xA189,
    A661_MAPHORZ_CONTAINER              = 0xA1B8,
    A661_NO_SERVICE_MONITOR             = 0xA4F0,
    A661_EXTERNAL_SOURCE                = 0xA188,
    A661_MULTI_STATE_BUTTON             = 0xA348,
    A661_GESTURE_AREA                   = 0xA1E0,
    A661_KEYBOARD_AREA                  = 0xA1E1,
    A661_SCROLL_WHEEL_AREA              = 0xA1E2,
    A661_ANIMATION_GROUP                = 0xA1E3,
    A661_ANIMATION_ONPARAM              = 0xA1E4,
    A661_ANIMATION_ROTATION             = 0xA1E5,
    A661_ANIMATION_SCALE                = 0xA1E6,
    A661_ANIMATION_TRANSLATION          = 0xA1E7,
    A661_MAPVERT_PANEL                  = 0xA1B6,
    A661_MAPVERT_CONTAINER              = 0xA1B5,
    A661_MAPHORZ_VERTEXBUFFER           = 0xA1A9,
    A661_MAP_BOUNDARY                   = 0xA1BA,

    // ids for messages with multiple parameters
    A661_POS_XY = 0xB320,
    A661_POS_XY2 = 0xB350,
    A661_POS_XY3 = 0xB380,
    A661_BOUND_XY = 0xB0D0,
    A661_BOUND_SIZE_XY = 0xB100,
    A661_FRAME_XY = 0xB230,
    A661_TRANSLATION_XY = 0xB510,
    A661_CENTER_XY = 0xB150,
    A661_ENTRY_ARRAY = 0xB190,
    A661_MINMAX_VALUES = 0xB580,
    A661_REF_POS_XY = 0xB691,
    A661_SIZE_XY = 0xB470,
    A661_PRP_SCREEN_XY = 0xB3E0,
    A661_PRP_XY = 0xB3B4,
    A661_PRP_LAT_LONG = 0xB3B0,
    A661_RANGE_XY = 0xB404,
    A661_SOURCE_XY = 0xB664,
    A661_SOURCE_DXDY = 0xB665,
    A661_MAPGRID_OFFSET = 0xB278,
    A661_MAPGRID_CELLSIZE = 0xB274,
    A661_AC_LAT_LONG = 0xB030,

    // ids for parameters
    A661_VISIBLE = 0xB530,
    A661_ENABLE = 0xB180,
    A661_AUTO_FOCUS_MOTION = 0xB2B9,
    A661_INNER_STATE_CHECK = 0xB244,
    A661_INNER_STATE_TOGGLE = 0xB258,
    A661_ENTRY_VALID = 0xB570,
    A661_BUFFER_OF_PARAM = 0xB110,
    A661_COLOR_INDEX = 0xB160,
    A661_FILL_INDEX = 0xB1E0,
    A661_SYMBOL_REFERENCE = 0xB4C0,
    A661_VISIBLE_CHILD = 0xB540,
    A661_STYLE_SET = 0xB4B0,
    A661_OPENING_ENTRY = 0xB560,
    A661_SELECTED_ENTRY = 0xB430,
    A661_ACTIVE_TABBED_PANEL = 0xB050,
    A661_CURSOR_POS = 0xB170,
    A661_FIRST_VISIBLE_ENTRY = 0xB200,
    A661_FIRST_ACCESS_ENTRY = 0xB1F0,
    A661_NEXT_FOCUSED_WIDGET = 0xB2B8,
    A661_NUMBER_OF_ENTRIES = 0xB2A0,
    A661_STRING = 0xB490,
    A661_BROADCAST_DATA = 0xB0C2,
    A661_PICTURE_REFERENCE = 0xB2F0,
    A661_ALTERN_PICTURE_REFERENCE = 0xB080,
    A661_STRING_ALTERNATE = 0xB498,
    A661_CENTER_X = 0xB130,
    A661_CENTER_Y = 0xB140,
    A661_LINE_LENGTH = 0xB270,
    A661_POS_X = 0xB300,
    A661_POS_Y = 0xB310,
    A661_POS_X2 = 0xB330,
    A661_POS_Y2 = 0xB340,
    A661_POS_X3 = 0xB360,
    A661_POS_Y3 = 0xB370,
    A661_SIZE_X = 0xB450,
    A661_SIZE_Y = 0xB460,
    A661_BOUND_X = 0xB0B0,
    A661_BOUND_Y = 0xB0C0,
    A661_BOUND_SIZE_X = 0xB0E0,
    A661_BOUND_SIZE_Y = 0xB0F0,
    A661_FRAME_X = 0xB210,
    A661_FRAME_Y = 0xB220,
    A661_TRANSLATION_X = 0xB4F0,
    A661_TRANSLATION_Y = 0xB500,
    A661_ORIENTATION = 0xB2C0,
    A661_ROTATION_ANGLE = 0xB410,
    A661_START_ANGLE = 0xB480,
    A661_END_ANGLE = 0xB1B0,
    A661_RADIUS = 0xB3F0,
    A661_INNER_RADIUS = 0xB240,
    A661_OUTER_RADIUS = 0xB2D0,
    A661_STRING_ARRAY = 0xB4A0,
    A661_ENABLE_ARRAY = 0xB1A0,
    A661_ENABLE_ENTRY_ARRAY = 0xB1A8,
    A661_ENTRY_POP_UP_ARRAY = 0xB1C0,
    A661_PICTURE_ARRAY = 0xB2E0,
    A661_TICS_COARSE = 0xB4D0,
    A661_TICS_FINE = 0xB4E0,
    A661_VALUE = 0xB520,
    A661_MASK_REFERENCE = 0xB280,
    A661_MAX_VALUE = 0xB610,
    A661_MIN_VALUE = 0xB620,
    A661_LEGEND_POSITION = 0xB260,
    A661_CURSOR_POS_BYTE = 0xB172,
    A661_FORMAT_STRING = 0xB550,
    A661_BUFFER_OF_MAPITEM = 0xB120,
    A661_BUFFER_OF_MAPVERT_ITEMS = 0xB125,
    A661_MAP_SYNCHRONIZATION_NUMBER = 0xB277,
    A661_SCREEN_RANGE = 0xB420,
    A661_RANGE = 0xB400,
    A661_RANGE_X = 0xB402,
    A661_RANGE_Y = 0xB403,
    A661_AC_LAT = 0xB010,
    A661_AC_LONG = 0xB020,
    A661_AC_ORIENTATION = 0xB040,
    A661_PRP_LAT = 0xB390,
    A661_PRP_LONG = 0xB3A0,
    A661_PRP_X = 0xB3B2,
    A661_PRP_Y = 0xB3B3,
    A661_PRP_SCREEN_X = 0xB3C0,
    A661_PRP_SCREEN_Y = 0xB3D0,
    A661_CLAMPING = 0xB501,
    A661_START_VALUE = 0xB502,
    A661_END_VALUE = 0xB503,
    A661_START_SCALED_VALUE = 0xB504,
    A661_END_SCALED_VALUE = 0xB505,
    A661_REF_POS_X = 0xB690,
    A661_REF_POS_Y = 0xB692,
    A661_BLINKING_TYPE = 0xB0A8,
    // supplement 5 extensions keywords
    A661_VISIBLE_CHILD_INDEX = 0xB550,
    A661_TAB_DIRECTION_WIDGET_ID_ARRAY = 0xB672,
    A661_INITIAL_FOCUS = 0xB6B0,
    A661_STOP_FORWARD = 0xB6B1,
    A661_STOP_BACKWARD = 0xB6B2,
    A661_ALLOW_CHANGE = 0xB6A1,
    A661_CURSOR_INDEX = 0xB6A0,
    // supplement 6 extensions keywords
    A661_PARAM_BUFFER_INDEX = 0xB111,
    // animations
    A661_ANIMATION_DURATION = 0xB703,
    A661_ANIMATION_DELAY = 0xB702,
    A661_ANIMATION_REPETITION = 0xB705,
    A661_ANIMATION_STATE = 0xB706,
    A661_ANIMATION_LAW_REF = 0xB704,
    A661_FROM_VALUE_X = 0xB70B,
    A661_FROM_VALUE_Y = 0xB70C,
    A661_TO_VALUE_X = 0xB711,
    A661_TO_VALUE_Y = 0xB712,
    A661_FROM_SCALE_X = 0xB708,
    A661_FROM_SCALE_Y = 0xB709,
    A661_TO_SCALE_X = 0xB70E,
    A661_TO_SCALE_Y = 0xB70F,
    A661_FROM_ANGLE = 0xB707,
    A661_TO_ANGLE = 0xB70D,
    A661_SELECT_ALL = 0xB438,
    A661_UNSELECT_ALL = 0xB43A,
    A661_SELECTED_ENTRY_ARRAY = 0xB439,

    // Commands
    A661_CMD_CREATE        = 0xCA01,
    A661_CMD_SET_PARAMETER = 0xCA02,
    A661_CMD_UA_REQUEST    = 0xCA03,
    A661_CMD_CREATE_SYMBOL = 0xCA04,

    // Notifications
    A661_NOTIFY_WIDGET_EVENT = 0xCC01,
    A661_NOTIFY_LAYER_EVENT  = 0xCC02,
    A661_NOTIFY_EXCEPTION    = 0xCC03,

    // constants for events
    A661_EVT_KEY = 0xE005,
    A661_EVT_INCREMENT = 0xE006,
    A661_EVT_CURSOR_POS_CHANGE = 0xE010,
    A661_EVT_FIRST_VIS_ENTRY_CHANGE = 0xE020,
    A661_EVT_FRAME_POS_CHANGE = 0xE030,
    A661_EVT_POPUP_CLOSED = 0xE040,
    A661_EVT_SEL_ENTRY_CHANGE = 0xE050,
    A661_EVT_SELECTION = 0xE060,
    A661_EVT_SELECTION_MAP = 0xE068,
    A661_EVT_STATE_CHANGE = 0xE070,
    A661_EVT_STRING_CHANGE = 0xE080,
    A661_EVT_STRING_CHANGE_ABORTED = 0xE090,
    A661_EVT_STRING_CONFIRMED = 0xE0A0,
    A661_EVT_TABBED_PANEL_CHANGE = 0xE0B0,
    A661_EVT_VALUE_CHANGE = 0xE0C0,
    A661_EVT_GESTURE_TAP = 0xE0F0,
    A661_EVT_GESTURE_DOUBLE_TAP = 0xE0F1,
    A661_EVT_GESTURE_PRESS_AND_HOLD = 0xE0F2,
    A661_EVT_GESTURE_PINCH = 0xE0F3,
    A661_EVT_GESTURE_ROTATE = 0xE0F4,
    A661_EVT_GESTURE_DRAG = 0xE0F5,
    A661_EVT_GESTURE_FLICK = 0xE0F6,
    A661_EVT_GESTURE_DIR_FLICK = 0xE0F7,
    A661_EVT_EDITBOX_OPENED = 0xE110,
    A661_EVT_POPUP_PANEL_CLOSED = 0xE120,
    A661_EVT_ITEM_SYNCHRONIZATION = 0xE150,
    A661_EVT_WATCHDOG_EXPIRED = 0xE200,
    A661_EVT_WATCHDOG_NORMAL = 0xE210,
    A661_EVT_CURSOR_ENTER = 0xE300,
    A661_EVT_CURSOR_INSIDE = 0xE310,
    A661_EVT_CURSOR_EXIT = 0xE320,
    A661_EVT_ANIMATION_STATUS_CHANGE = 0xE509,

    // specific extensions events
    A661_EVT_CURSOR_EVENT = 0xE305,
    A661_EVT_MULT_SELECTION = 0xE058
};
}

using namespace A661Constants;
const static QMap<QString , QString> arincToColorIndex =
{

    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorDEFAULT)) , A661_ColorDEFAULT_INDEX),
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorBLACK)) , A661_ColorBLACK_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorBLUE)) , A661_ColorBLUE_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorDARKGREEN)) , A661_ColorDARKGREEN_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorGREEN)) , A661_ColorGREEN_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorORANGE)) , A661_ColorORANGE_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorRED)) , A661_ColorRED_INDEX) ,
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorWHITE)) , A661_ColorWHITE_INDEX),
    std::make_pair(QString::number(static_cast<int>(A661Constant8Bit::A661_ColorYELLOW)) , A661_ColorYELLOW_INDEX)
};

const static QMap<QString , QString> colorToArincIndex =
{
    std::make_pair(A661_ColorDEFAULT_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorDEFAULT)) ) ,
    std::make_pair(A661_ColorBLACK_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorBLACK))) ,
    std::make_pair(A661_ColorBLUE_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorBLUE))) ,
    std::make_pair(A661_ColorDARKGREEN_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorDARKGREEN))) ,
    std::make_pair(A661_ColorGREEN_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorGREEN))) ,
    std::make_pair(A661_ColorORANGE_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorORANGE))) ,
    std::make_pair(A661_ColorRED_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorRED))) ,
    std::make_pair(A661_ColorWHITE_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorWHITE))),
    std::make_pair(A661_ColorYELLOW_INDEX, QString::number(static_cast<int>(A661Constant8Bit::A661_ColorYELLOW)))
};

const static QMap<QString , QString> colorIndexToColor =
{
    std::make_pair(A661_ColorDEFAULT_INDEX , "DEFAULT") ,
    std::make_pair(A661_ColorBLACK_INDEX , "black") ,
    std::make_pair(A661_ColorBLUE_INDEX , "blue") ,
    std::make_pair(A661_ColorDARKGREEN_INDEX , "darkgreen") ,
    std::make_pair(A661_ColorGREEN_INDEX , "green") ,
    std::make_pair(A661_ColorORANGE_INDEX , "orange") ,
    std::make_pair(A661_ColorRED_INDEX , "red") ,
    std::make_pair(A661_ColorWHITE_INDEX , "white"),
    std::make_pair(A661_ColorYELLOW_INDEX , "yellow")
};

const static QMap<QString , QString> colorToColorIndex =
{
    std::make_pair("DEFAULT", A661_ColorDEFAULT_INDEX) ,
    std::make_pair("black", A661_ColorBLACK_INDEX) ,
    std::make_pair("blue", A661_ColorBLUE_INDEX) ,
    std::make_pair("darkgreen", A661_ColorDARKGREEN_INDEX) ,
    std::make_pair("green", A661_ColorGREEN_INDEX) ,
    std::make_pair("orange", A661_ColorORANGE_INDEX) ,
    std::make_pair("red", A661_ColorRED_INDEX) ,
    std::make_pair("white", A661_ColorWHITE_INDEX),
    std::make_pair("yellow", A661_ColorYELLOW_INDEX)
};

#endif // ARINCCONSTANTS_H
