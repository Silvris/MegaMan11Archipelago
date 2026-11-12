#pragma once

static bool IsDeathlinkOccurring = false;

bool InitializeHooks();
void ApplyEnergylinkStatus(bool status);
void SetWily3Requirement(int req);