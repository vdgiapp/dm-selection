#if defined _dm_selection_included
    #endinput
#endif
#define _dm_selection_included

#if !defined _INC_open_mp && !defined _INC_a_samp
    #tryinclude <open.mp>
    #if !defined _INC_open_mp
        #include <a_samp>
    #endif
#endif

#include <PawnPlus>
#tryinclude <td-streamer-player>

#if defined _TDS_player_included || !defined _INC_open_mp
    #define DMS_PlayerTextDrawColour PlayerTextDrawColor
    #define DMS_PlayerTextDrawBoxColour PlayerTextDrawBoxColor
    #define DMS_PlayerTextDrawBackgroundColour PlayerTextDrawBackgroundColor
#else
    #define DMS_PlayerTextDrawColour PlayerTextDrawColour
    #define DMS_PlayerTextDrawBoxColour PlayerTextDrawBoxColour
    #define DMS_PlayerTextDrawBackgroundColour PlayerTextDrawBackgroundColour
#endif

#if defined _INC_open_mp
    #define DMS_FONT_0 TEXT_DRAW_FONT_0
    #define DMS_FONT_1 TEXT_DRAW_FONT_1
    #define DMS_FONT_PREVIEW TEXT_DRAW_FONT_MODEL_PREVIEW
    #define DMS_ALIGN_CENTER TEXT_DRAW_ALIGN_CENTER
#else
    #define DMS_FONT_0 (0)
    #define DMS_FONT_1 (1)
    #define DMS_FONT_PREVIEW (5)
    #define DMS_ALIGN_CENTER (2)
#endif

#define DM_SELECTION_VERSION "2.0.0"
#define DM_SELECTION_VERSION_ID 200
#define DMS_INVALID_LIST_ID (-1)
#define DMS_ITEMS_PER_PAGE (21)
#define DMS_ITEMS_PER_ROW (7)
#define DMS_DIALOG_BASE_X (75.0)
#define DMS_DIALOG_BASE_Y (130.0)
#define DMS_DIALOG_WIDTH (550.0)
#define DMS_DIALOG_HEIGHT (180.0)
#define DMS_SPRITE_WIDTH (60.0)
#define DMS_SPRITE_HEIGHT (70.0)

forward OnPlayerModelSelection(playerid, response, listid, modelid);
forward OnPlayerModelSelectionEx(playerid, response, listid, modelid, extraid);

enum _:DMS_ITEM_DATA
{
    DMS_ITEM_MODEL,
    String:DMS_ITEM_NAME,
    DMS_ITEM_EXTRA,
    Float:DMS_ITEM_ROT_X,
    Float:DMS_ITEM_ROT_Y,
    Float:DMS_ITEM_ROT_Z,
    Float:DMS_ITEM_ZOOM
};

enum _:DMS_LIST_DATA
{
    List:DMS_LIST_ITEMS
};

enum _:DMS_PLAYER_DATA
{
    bool:DMS_PLAYER_ACTIVE,
    DMS_PLAYER_LIST,
    DMS_PLAYER_PAGE,
    DMS_PLAYER_OPEN_TICK,
    DMS_PLAYER_DIALOG_COLOR,
    DMS_PLAYER_PREVIEW_COLOR
};

static Pool:DMS_Lists = INVALID_POOL;
static bool:DMS_ClickHandlersRegistered;
static DMS_Player[MAX_PLAYERS][DMS_PLAYER_DATA];
static PlayerText:DMS_Background[MAX_PLAYERS];
static PlayerText:DMS_Header[MAX_PLAYERS];
static PlayerText:DMS_Page[MAX_PLAYERS];
static PlayerText:DMS_Next[MAX_PLAYERS];
static PlayerText:DMS_Previous[MAX_PLAYERS];
static PlayerText:DMS_Cancel[MAX_PLAYERS];
static PlayerText:DMS_Preview[MAX_PLAYERS][DMS_ITEMS_PER_PAGE];
static PlayerText:DMS_Name[MAX_PLAYERS][DMS_ITEMS_PER_PAGE];
static DMS_VisibleItem[MAX_PLAYERS][DMS_ITEMS_PER_PAGE];

static stock DMS_ResetPlayer(playerid)
{
    DMS_Player[playerid][DMS_PLAYER_ACTIVE] = false;
    DMS_Player[playerid][DMS_PLAYER_LIST] = DMS_INVALID_LIST_ID;
    DMS_Player[playerid][DMS_PLAYER_PAGE] = 0;
    DMS_Background[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DMS_Header[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DMS_Page[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DMS_Next[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DMS_Previous[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DMS_Cancel[playerid] = PlayerText:INVALID_TEXT_DRAW;

    for (new slot; slot < DMS_ITEMS_PER_PAGE; slot++)
    {
        DMS_Preview[playerid][slot] = PlayerText:INVALID_TEXT_DRAW;
        DMS_Name[playerid][slot] = PlayerText:INVALID_TEXT_DRAW;
        DMS_VisibleItem[playerid][slot] = -1;
    }
    return 1;
}

static stock bool:DMS_GetListData(listid, data[DMS_LIST_DATA])
{
    return pool_valid(DMS_Lists) && pool_has(DMS_Lists, listid) && pool_get_arr(DMS_Lists, listid, data);
}

static stock bool:DMS_GetItemData(listid, itemid, data[DMS_ITEM_DATA])
{
    new list[DMS_LIST_DATA];
    return DMS_GetListData(listid, list) && 0 <= itemid < list_size(list[DMS_LIST_ITEMS]) && list_get_arr(list[DMS_LIST_ITEMS], itemid, data);
}

stock DMS_GetVersion(version[], size = sizeof version)
{
    return format(version, size, "%s", DM_SELECTION_VERSION);
}

stock DMS_CreateList()
{
    if (!pool_valid(DMS_Lists))
    {
        DMS_Lists = pool_new();
    }
    new data[DMS_LIST_DATA];
    data[DMS_LIST_ITEMS] = list_new();
    return pool_add_arr(DMS_Lists, data);
}

stock bool:DMS_IsValidList(listid)
{
    return pool_valid(DMS_Lists) && pool_has(DMS_Lists, listid);
}

stock DMS_GetListSize(listid)
{
    new data[DMS_LIST_DATA];
    if (!DMS_GetListData(listid, data))
    {
        return 0;
    }
    return list_size(data[DMS_LIST_ITEMS]);
}

stock DMS_AddItem(listid, modelid, const name[], extraid = 0, Float:rotX = 0.0, Float:rotY = 0.0, Float:rotZ = 0.0, Float:zoom = 1.0)
{
    new list[DMS_LIST_DATA];
    if (!DMS_GetListData(listid, list))
    {
        return -1;
    }
    new item[DMS_ITEM_DATA];
    item[DMS_ITEM_MODEL] = modelid;
    item[DMS_ITEM_NAME] = str_acquire(str_new(name));
    item[DMS_ITEM_EXTRA] = extraid;
    item[DMS_ITEM_ROT_X] = rotX;
    item[DMS_ITEM_ROT_Y] = rotY;
    item[DMS_ITEM_ROT_Z] = rotZ;
    item[DMS_ITEM_ZOOM] = zoom;
    return list_add_arr(list[DMS_LIST_ITEMS], item);
}

stock bool:DMS_SetItem(listid, itemid, modelid, const name[], extraid = 0, Float:rotX = 0.0, Float:rotY = 0.0, Float:rotZ = 0.0, Float:zoom = 1.0)
{
    new list[DMS_LIST_DATA], item[DMS_ITEM_DATA];
    if (!DMS_GetListData(listid, list) || !(0 <= itemid < list_size(list[DMS_LIST_ITEMS])))
    {
        return false;
    }
    list_get_arr(list[DMS_LIST_ITEMS], itemid, item);
    str_delete(item[DMS_ITEM_NAME]);
    item[DMS_ITEM_MODEL] = modelid;
    item[DMS_ITEM_NAME] = str_acquire(str_new(name));
    item[DMS_ITEM_EXTRA] = extraid;
    item[DMS_ITEM_ROT_X] = rotX;
    item[DMS_ITEM_ROT_Y] = rotY;
    item[DMS_ITEM_ROT_Z] = rotZ;
    item[DMS_ITEM_ZOOM] = zoom;
    list_set_arr(list[DMS_LIST_ITEMS], itemid, item);
    return true;
}

stock bool:DMS_RemoveItem(listid, itemid)
{
    new list[DMS_LIST_DATA], item[DMS_ITEM_DATA];
    if (!DMS_GetListData(listid, list) || !(0 <= itemid < list_size(list[DMS_LIST_ITEMS])))
    {
        return false;
    }
    list_get_arr(list[DMS_LIST_ITEMS], itemid, item);
    str_delete(item[DMS_ITEM_NAME]);
    list_remove(list[DMS_LIST_ITEMS], itemid);
    return true;
}

stock bool:DMS_GetItem(listid, itemid, &modelid, name[], size = sizeof name, &extraid = 0, &Float:rotX = 0.0, &Float:rotY = 0.0, &Float:rotZ = 0.0, &Float:zoom = 1.0)
{
    new item[DMS_ITEM_DATA];
    if (!DMS_GetItemData(listid, itemid, item))
    {
        return false;
    }
    modelid = item[DMS_ITEM_MODEL];
    str_get(item[DMS_ITEM_NAME], name, size);
    extraid = item[DMS_ITEM_EXTRA];
    rotX = item[DMS_ITEM_ROT_X];
    rotY = item[DMS_ITEM_ROT_Y];
    rotZ = item[DMS_ITEM_ROT_Z];
    zoom = item[DMS_ITEM_ZOOM];
    return true;
}

stock bool:DMS_ClearList(listid)
{
    new list[DMS_LIST_DATA], item[DMS_ITEM_DATA];
    if (!DMS_GetListData(listid, list))
    {
        return false;
    }
    for (new index, count = list_size(list[DMS_LIST_ITEMS]); index < count; index++)
    {
        list_get_arr(list[DMS_LIST_ITEMS], index, item);
        str_delete(item[DMS_ITEM_NAME]);
    }
    list_clear(list[DMS_LIST_ITEMS]);
    return true;
}

stock bool:DMS_DestroyList(listid)
{
    new list[DMS_LIST_DATA];
    if (!DMS_GetListData(listid, list))
    {
        return false;
    }
    DMS_ClearList(listid);
    list_delete(list[DMS_LIST_ITEMS]);
    pool_remove(DMS_Lists, listid);
    return true;
}

static stock PlayerText:DMS_CreatePageTextDraw(playerid, Float:x, Float:y)
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, "0/0");
    PlayerTextDrawUseBox(playerid, textdraw, false);
    PlayerTextDrawLetterSize(playerid, textdraw, 0.4, 1.5);
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_1);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    DMS_PlayerTextDrawColour(playerid, textdraw, 1296911871);
    PlayerTextDrawShow(playerid, textdraw);
    return textdraw;
}

static stock PlayerText:DMS_CreateButton(playerid, Float:x, Float:y, Float:width, Float:height, const text[], background = 0x000000FF, color = 0xFFFFFFFF)
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawUseBox(playerid, textdraw, true);
    DMS_PlayerTextDrawBoxColour(playerid, textdraw, background);
    DMS_PlayerTextDrawBackgroundColour(playerid, textdraw, background);
    PlayerTextDrawLetterSize(playerid, textdraw, 0.3, 1.1);
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_1);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    DMS_PlayerTextDrawColour(playerid, textdraw, color);
    PlayerTextDrawSetSelectable(playerid, textdraw, true);
    PlayerTextDrawAlignment(playerid, textdraw, DMS_ALIGN_CENTER);
    PlayerTextDrawTextSize(playerid, textdraw, height, width);
    PlayerTextDrawShow(playerid, textdraw);
    return textdraw;
}

static stock PlayerText:DMS_CreateHeader(playerid, Float:x, Float:y, const text[])
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawUseBox(playerid, textdraw, false);
    PlayerTextDrawLetterSize(playerid, textdraw, 0.4, 1.5);
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_1);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    DMS_PlayerTextDrawColour(playerid, textdraw, 0xACCBF1FF);
    PlayerTextDrawShow(playerid, textdraw);
    PlayerTextDrawSetString(playerid, textdraw, text);
    return textdraw;
}

static stock PlayerText:DMS_CreateBackground(playerid, Float:x, Float:y, Float:width, Float:height, color)
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, "                                            ~n~");
    PlayerTextDrawUseBox(playerid, textdraw, true);
    DMS_PlayerTextDrawBoxColour(playerid, textdraw, color);
    PlayerTextDrawLetterSize(playerid, textdraw, 5.0, 5.0);
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_0);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    DMS_PlayerTextDrawColour(playerid, textdraw, 0x000000FF);
    PlayerTextDrawTextSize(playerid, textdraw, width, height);
    DMS_PlayerTextDrawBackgroundColour(playerid, textdraw, color);
    PlayerTextDrawShow(playerid, textdraw);
    return textdraw;
}

static stock PlayerText:DMS_CreatePreview(playerid, modelid, Float:x, Float:y, Float:rotX, Float:rotY, Float:rotZ, Float:zoom, color)
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, "");
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_PREVIEW);
    DMS_PlayerTextDrawColour(playerid, textdraw, 0xFFFFFFFF);
    DMS_PlayerTextDrawBackgroundColour(playerid, textdraw, color);
    PlayerTextDrawTextSize(playerid, textdraw, DMS_SPRITE_WIDTH, DMS_SPRITE_HEIGHT);
    PlayerTextDrawSetPreviewModel(playerid, textdraw, modelid);
    PlayerTextDrawSetPreviewRot(playerid, textdraw, rotX, rotY, rotZ, zoom);
    PlayerTextDrawSetSelectable(playerid, textdraw, true);
    PlayerTextDrawShow(playerid, textdraw);
    return textdraw;
}

static stock PlayerText:DMS_CreateItemName(playerid, Float:x, Float:y, const text[])
{
    new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, text);
    PlayerTextDrawUseBox(playerid, textdraw, false);
    PlayerTextDrawLetterSize(playerid, textdraw, 0.18, 0.8);
    PlayerTextDrawFont(playerid, textdraw, DMS_FONT_1);
    PlayerTextDrawSetShadow(playerid, textdraw, 0);
    PlayerTextDrawSetOutline(playerid, textdraw, 0);
    DMS_PlayerTextDrawColour(playerid, textdraw, 0xACCBF1FF);
    PlayerTextDrawShow(playerid, textdraw);
    PlayerTextDrawSetString(playerid, textdraw, text);
    return textdraw;
}

static stock DMS_DestroyPage(playerid)
{
    for (new slot; slot < DMS_ITEMS_PER_PAGE; slot++) {
        if (DMS_Preview[playerid][slot] != PlayerText:INVALID_TEXT_DRAW) {
            PlayerTextDrawDestroy(playerid, DMS_Preview[playerid][slot]);
            DMS_Preview[playerid][slot] = PlayerText:INVALID_TEXT_DRAW;
        }
        if (DMS_Name[playerid][slot] != PlayerText:INVALID_TEXT_DRAW) {
            PlayerTextDrawDestroy(playerid, DMS_Name[playerid][slot]);
            DMS_Name[playerid][slot] = PlayerText:INVALID_TEXT_DRAW;
        }
        DMS_VisibleItem[playerid][slot] = -1;
    }
    return 1;
}

static stock DMS_GetPageCount(listid)
{
    new count = DMS_GetListSize(listid);
    return count ? (count + DMS_ITEMS_PER_PAGE - 1) / DMS_ITEMS_PER_PAGE : 0;
}

static stock DMS_UpdatePageLabel(playerid)
{
    new text[32];
    format(text, sizeof text, "%d/%d", DMS_Player[playerid][DMS_PLAYER_PAGE] + 1, DMS_GetPageCount(DMS_Player[playerid][DMS_PLAYER_LIST]));
    PlayerTextDrawSetString(playerid, DMS_Page[playerid], text);
    return 1;
}

static stock DMS_DrawPage(playerid)
{
    DMS_DestroyPage(playerid);
    new listid = DMS_Player[playerid][DMS_PLAYER_LIST];
    new first = DMS_Player[playerid][DMS_PLAYER_PAGE] * DMS_ITEMS_PER_PAGE;
    new count = DMS_GetListSize(listid);
    new item[DMS_ITEM_DATA], name[256];
    new Float:baseX = DMS_DIALOG_BASE_X;
    new Float:baseY = DMS_DIALOG_BASE_Y - (DMS_SPRITE_HEIGHT * 0.33);
    new lineTracker;
    for (new slot; slot < DMS_ITEMS_PER_PAGE && first + slot < count; slot++)
    {
        new itemid = first + slot;
        DMS_GetItemData(listid, itemid, item);
        str_get(item[DMS_ITEM_NAME], name, sizeof name);
        if (lineTracker == 0)
        {
            baseX = DMS_DIALOG_BASE_X + 25.0;
            baseY += DMS_SPRITE_HEIGHT + 1.0;
        }
        DMS_Preview[playerid][slot] = DMS_CreatePreview(playerid, item[DMS_ITEM_MODEL], baseX, baseY, item[DMS_ITEM_ROT_X], item[DMS_ITEM_ROT_Y], item[DMS_ITEM_ROT_Z], item[DMS_ITEM_ZOOM], DMS_Player[playerid][DMS_PLAYER_PREVIEW_COLOR]);
        DMS_Name[playerid][slot] = DMS_CreateItemName(playerid, baseX + 2.0, baseY + 2.0, name);
        DMS_VisibleItem[playerid][slot] = itemid;
        baseX += DMS_SPRITE_WIDTH + 1.0;
        lineTracker++;
        if (lineTracker == DMS_ITEMS_PER_ROW)
        {
            lineTracker = 0;
        }
    }
    DMS_UpdatePageLabel(playerid);
    return 1;
}

stock HideModelSelectionMenu(playerid)
{
    if (!DMS_Player[playerid][DMS_PLAYER_ACTIVE])
    {
        return 0;
    }
    DMS_DestroyPage(playerid);
    PlayerTextDrawDestroy(playerid, DMS_Background[playerid]);
    PlayerTextDrawDestroy(playerid, DMS_Header[playerid]);
    PlayerTextDrawDestroy(playerid, DMS_Page[playerid]);
    PlayerTextDrawDestroy(playerid, DMS_Next[playerid]);
    PlayerTextDrawDestroy(playerid, DMS_Previous[playerid]);
    PlayerTextDrawDestroy(playerid, DMS_Cancel[playerid]);
    DMS_ResetPlayer(playerid);
    CancelSelectTextDraw(playerid);
    return 1;
}

stock ShowModelSelectionMenu(playerid, listid, const header[], dialogColor = 0x1C2024FF, previewColor = 0x88888899, selectionColor = 0xFFFF00AA)
{
    if (!DMS_IsValidList(listid) || DMS_GetListSize(listid) == 0 || !IsPlayerConnected(playerid))
    {
        return 0;
    }
    if (DMS_Player[playerid][DMS_PLAYER_ACTIVE])
    {
        HideModelSelectionMenu(playerid);
    }
    DMS_Player[playerid][DMS_PLAYER_ACTIVE] = true;
    DMS_Player[playerid][DMS_PLAYER_LIST] = listid;
    DMS_Player[playerid][DMS_PLAYER_PAGE] = 0;
    DMS_Player[playerid][DMS_PLAYER_OPEN_TICK] = GetTickCount();
    DMS_Player[playerid][DMS_PLAYER_DIALOG_COLOR] = dialogColor;
    DMS_Player[playerid][DMS_PLAYER_PREVIEW_COLOR] = previewColor;
    DMS_Background[playerid] = DMS_CreateBackground(playerid, DMS_DIALOG_BASE_X + 15.0, DMS_DIALOG_BASE_Y + 20.0, DMS_DIALOG_WIDTH - 15.0, DMS_DIALOG_HEIGHT, dialogColor);
    DMS_Header[playerid] = DMS_CreateHeader(playerid, DMS_DIALOG_BASE_X + 25.0, DMS_DIALOG_BASE_Y + 25.0, header);
    DMS_Page[playerid] = DMS_CreatePageTextDraw(playerid, DMS_DIALOG_BASE_X + 25.0, DMS_DIALOG_BASE_Y + 267.0);
    DMS_Next[playerid] = DMS_CreateButton(playerid, DMS_DIALOG_WIDTH - 51.0, DMS_DIALOG_BASE_Y + DMS_DIALOG_HEIGHT + 90.0, 50.0, 16.0, ">>>", 1296911871);
    DMS_Previous[playerid] = DMS_CreateButton(playerid, DMS_DIALOG_WIDTH - 111.0, DMS_DIALOG_BASE_Y + DMS_DIALOG_HEIGHT + 90.0, 50.0, 16.0, "<<<", 1296911871);
    DMS_Cancel[playerid] = DMS_CreateButton(playerid, DMS_DIALOG_WIDTH - 51.0, DMS_DIALOG_BASE_Y + DMS_DIALOG_HEIGHT - 152.0, 50.0, 16.0, "X", 0xED2F21FF, 0xFFFFFFFF);
    DMS_DrawPage(playerid);
    SelectTextDraw(playerid, selectionColor);
    return 1;
}

stock DMS_Show(playerid, listid, const header[], dialogColor = 0x1C2024FF, previewColor = 0x88888899, selectionColor = 0xFFFF00AA)
{
    return ShowModelSelectionMenu(playerid, listid, header, dialogColor, previewColor, selectionColor);
}

stock DMS_Hide(playerid)
{
    return HideModelSelectionMenu(playerid);
}

static stock DMS_Respond(playerid, response, itemid = -1)
{
    new listid = DMS_Player[playerid][DMS_PLAYER_LIST];
    new modelid = -1, extraid = 0, item[DMS_ITEM_DATA];
    if (response && DMS_GetItemData(listid, itemid, item))
    {
        modelid = item[DMS_ITEM_MODEL];
        extraid = item[DMS_ITEM_EXTRA];
    }
    HideModelSelectionMenu(playerid);
    PlayerPlaySound(playerid, response ? 1083 : 1085, 0.0, 0.0, 0.0);
    CallLocalFunction("OnPlayerModelSelection", "dddd", playerid, response, listid, modelid);
    CallLocalFunction("OnPlayerModelSelectionEx", "ddddd", playerid, response, listid, modelid, extraid);
    return 1;
}

forward public DMS_OnGameModeInit();
public DMS_OnGameModeInit()
{
    if (!DMS_ClickHandlersRegistered)
    {
        pawn_register_callback("OnPlayerClickTextDraw", "DMS_OnPlayerClickTextDraw", handler_return | handler_args);
        pawn_register_callback("OnPlayerClickPlayerTextDraw", "DMS_OnPlayerClickPlayerTD", handler_return | handler_args);
        DMS_ClickHandlersRegistered = true;
    }
    return false;
}

forward public DMS_OnPlayerConnect(playerid);
public DMS_OnPlayerConnect(playerid)
{
    DMS_ResetPlayer(playerid);
    return false;
}

forward public DMS_OnPlayerDisconnect(playerid, reason);
public DMS_OnPlayerDisconnect(playerid, reason)
{
    if (DMS_Player[playerid][DMS_PLAYER_ACTIVE])
    {
        HideModelSelectionMenu(playerid);
    }
    return false;
}

forward public DMS_OnPlayerClickTextDraw(&ret, playerid, Text:clickedid);
public DMS_OnPlayerClickTextDraw(&ret, playerid, Text:clickedid)
{
    if (!DMS_Player[playerid][DMS_PLAYER_ACTIVE] || clickedid != Text:INVALID_TEXT_DRAW)
    {
        return false;
    }
    ret = DMS_Respond(playerid, false);
    return true;
}

forward public DMS_OnPlayerClickPlayerTD(&ret, playerid, PlayerText:playertextid);
public DMS_OnPlayerClickPlayerTD(&ret, playerid, PlayerText:playertextid)
{
    if (!DMS_Player[playerid][DMS_PLAYER_ACTIVE])
    {
        return false;
    }
    if (GetTickCount() - DMS_Player[playerid][DMS_PLAYER_OPEN_TICK] < 200)
    {
        ret = 1;
        return true;
    }
    if (playertextid == DMS_Cancel[playerid])
    {
        ret = DMS_Respond(playerid, false);
        return true;
    }
    if (playertextid == DMS_Next[playerid])
    {
        new lastPage = DMS_GetPageCount(DMS_Player[playerid][DMS_PLAYER_LIST]) - 1;
        if (DMS_Player[playerid][DMS_PLAYER_PAGE] < lastPage)
        {
            DMS_Player[playerid][DMS_PLAYER_PAGE]++;
            DMS_DrawPage(playerid);
            PlayerPlaySound(playerid, 1083, 0.0, 0.0, 0.0);
        } else
        {
            PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
        }
        ret = 1;
        return true;
    }
    if (playertextid == DMS_Previous[playerid])
    {
        if (DMS_Player[playerid][DMS_PLAYER_PAGE] > 0)
        {
            DMS_Player[playerid][DMS_PLAYER_PAGE]--;
            DMS_DrawPage(playerid);
            PlayerPlaySound(playerid, 1084, 0.0, 0.0, 0.0);
        }
        else
        {
            PlayerPlaySound(playerid, 1085, 0.0, 0.0, 0.0);
        }
        ret = 1;
        return true;
    }
    for (new slot; slot < DMS_ITEMS_PER_PAGE; slot++)
    {
        if (playertextid == DMS_Preview[playerid][slot] && DMS_VisibleItem[playerid][slot] != -1)
        {
            ret = DMS_Respond(playerid, true, DMS_VisibleItem[playerid][slot]);
            return true;
        }
    }
    return false;
}

forward public _pp@on_init@0DMS();
public _pp@on_init@0DMS()
{
    DMS_Lists = pool_new();
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
    {
        DMS_ResetPlayer(playerid);
    }
    DMS_ClickHandlersRegistered = false;
    pawn_register_callback("OnGameModeInit", "DMS_OnGameModeInit");
    pawn_register_callback("OnPlayerConnect", "DMS_OnPlayerConnect");
    pawn_register_callback("OnPlayerDisconnect", "DMS_OnPlayerDisconnect");
}

forward public _pp@on_exit@0DMS();
public _pp@on_exit@0DMS()
{
    if (!pool_valid(DMS_Lists))
    {
        return;
    }
    new list[DMS_LIST_DATA];
    for (new Iter:iterator = pool_iter(DMS_Lists); iter_inside(iterator); iter_move_next(iterator))
    {
        if (!iter_sizeof(iterator))
        {
            continue;
        }
        iter_get_arr(iterator, list);
        new item[DMS_ITEM_DATA];
        for (new index, count = list_size(list[DMS_LIST_ITEMS]); index < count; index++)
        {
            list_get_arr(list[DMS_LIST_ITEMS], index, item);
            str_delete(item[DMS_ITEM_NAME]);
        }
        list_delete(list[DMS_LIST_ITEMS]);
    }
    pool_delete(DMS_Lists);
    DMS_Lists = INVALID_POOL;
}
