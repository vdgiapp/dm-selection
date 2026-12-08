#include <open.mp>
#include <dm-selection>

new VehicleList;

main() {}

public OnGameModeInit()
{
    VehicleList = DMS_CreateList();

    DMS_AddItem(VehicleList, 411, "Infernus", 1001);
    DMS_AddItem(VehicleList, 522, "NRG-500 Race Setup", 1002, -10.0, 0.0, 25.0, 1.2);
    DMS_AddItem(VehicleList, 451, "Turismo", 1003);
    return 1;
}

public OnPlayerConnect(playerid)
{
    SendClientMessage(playerid, -1, "Use /vehicles to open dm-selection.");
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/vehicles", true))
    {
        DMS_Show(playerid, VehicleList, "Choose a vehicle");
        return 1;
    }
    return 0;
}

public OnPlayerDisconnect(playerid, reason)
{
    return 1;
}

public OnPlayerClickTextDraw(playerid, Text:clickedid)
{
    return 0;
}

public OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
    return 0;
}

public OnPlayerModelSelection(playerid, response, listid, modelid)
{
    return 1;
}

public OnPlayerModelSelectionEx(playerid, response, listid, modelid, extraid)
{
    if (response && listid == VehicleList)
    {
        new Float:x, Float:y, Float:z, Float:angle;
        GetPlayerPos(playerid, x, y, z);
        GetPlayerFacingAngle(playerid, angle);

        new vehicleid = CreateVehicle(modelid, x + 3.0, y, z, angle, random(126), random(126), -1);
        if (vehicleid != INVALID_VEHICLE_ID)
        {
            PutPlayerInVehicle(playerid, vehicleid, 0);
            SendClientMessage(playerid, 0x6FCF97FF, "Vehicle created. Use /vehicles to choose another one.");
        }
    }
    return 1;
}
