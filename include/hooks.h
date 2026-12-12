#pragma once

static bool IsDeathlinkOccurring = false;

bool InitializeHooks();
void ApplyEnergylinkStatus(bool status);
void ApplyConsumablesStatus(bool consumables);
void SetDeathlinkOccurring();
void SetWily3Requirement(int req);