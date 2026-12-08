# dm-selection

[![GitHub release](https://img.shields.io/github/v/release/vdgiapp/dm-selection)](https://github.com/vdgiapp/dm-selection/releases)

> Dynamic model selection menus for SA-MP and open.mp.

![Image](Documentation/image.png)

Version 2.0 replaces the fixed list, item, name, rotation and custom-menu arrays with PawnPlus containers. Lists and item names are limited by available memory instead of compile-time constants.

## Requirements

- [PawnPlus](https://github.com/IS4Code/PawnPlus)
- Optional: [samp-td-streamer](https://github.com/kristoisberg/samp-td-streamer)

`dm-selection` includes PawnPlus automatically. It also uses `#tryinclude <td-streamer-player>`, so the optional streamer is enabled automatically when installed.

## sampctl

```bash
sampctl package install vdgiapp/dm-selection
```

open.mp stdlib provides the modern API while PawnPlus provides dynamic containers and callback registration. SA-MP remains supported through `<a_samp>`. The textdraw streamer remains optional.

## Include

open.mp:

```pawn
#include <open.mp>
#include <dm-selection>
```

SA-MP:

```pawn
#include <a_samp>
#include <dm-selection>
```

PawnPlus is included by `dm-selection`. If `td-streamer-player` is installed, it is detected and included automatically.

The callbacks `OnGameModeInit`, `OnPlayerConnect`, `OnPlayerDisconnect`, `OnPlayerClickTextDraw`, and `OnPlayerClickPlayerTextDraw` must exist in the gamemode. They may return their normal values; dm-selection registers its handlers through PawnPlus.

## Usage

```pawn
new VehicleList;

public OnGameModeInit()
{
    VehicleList = DMS_CreateList();
    DMS_AddItem(VehicleList, 411, "Infernus", 1001);
    DMS_AddItem(VehicleList, 522, "NRG-500 Race Setup", 1002, -10.0, 0.0, 25.0, 1.2);
    return 1;
}

public OnPlayerConnect(playerid)
{
    DMS_Show(playerid, VehicleList, "Choose a vehicle");
    return 1;
}

public OnPlayerModelSelectionEx(playerid, response, listid, modelid, extraid)
{
    if (response && listid == VehicleList)
    {
        printf("Selected model %d with extra ID %d", modelid, extraid);
    }
    return 1;
}
```

Names have no special tags in v2.0. The value passed to `DMS_AddItem` is displayed exactly as provided, including spaces.

## API

```pawn
DMS_CreateList();
bool:DMS_IsValidList(listid);
DMS_GetListSize(listid);
DMS_AddItem(listid, modelid, const name[], extraid = 0, Float:rotX = 0.0, Float:rotY = 0.0, Float:rotZ = 0.0, Float:zoom = 1.0);
bool:DMS_SetItem(listid, itemid, modelid, const name[], extraid = 0, Float:rotX = 0.0, Float:rotY = 0.0, Float:rotZ = 0.0, Float:zoom = 1.0);
bool:DMS_GetItem(listid, itemid, &modelid, name[], size = sizeof name, &extraid, &Float:rotX, &Float:rotY, &Float:rotZ, &Float:zoom);
bool:DMS_RemoveItem(listid, itemid);
bool:DMS_ClearList(listid);
bool:DMS_DestroyList(listid);
DMS_Show(playerid, listid, const header[], dialogColor = 0x1C2024FF, previewColor = 0x88888899, selectionColor = 0xFFFF00AA);
DMS_Hide(playerid);
```

Compatibility aliases retained:

```pawn
ShowModelSelectionMenu(playerid, listid, const header[], dialogColor, previewColor, selectionColor);
HideModelSelectionMenu(playerid);
```

## Callbacks

```pawn
OnPlayerModelSelection(playerid, response, listid, modelid);
OnPlayerModelSelectionEx(playerid, response, listid, modelid, extraid);
```

Both callbacks are called after a selection or cancellation. On cancellation, `response` is `0` and `modelid` is `-1`.

## Migration from v1

- Replace `#include <mSelection>` with `#include <dm-selection>`.
- Build lists with `DMS_CreateList` and `DMS_AddItem`.
- Remove `[ModelID]` and `[VehicleName]`; pass the desired display name directly.
- PawnPlus and its runtime plugin are required; `dm-selection` includes its header automatically.
- `OnPlayerModelSelectionEx` now consistently receives `(playerid, response, listid, modelid, extraid)`.
