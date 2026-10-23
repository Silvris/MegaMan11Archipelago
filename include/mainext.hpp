#pragma once
#include "mm11.hpp"


static sSaveDataExt* SaveData = NULL;
static sMainExt* MainExt = NULL;

class sRenderExt //separating this out from normal sRender because we have to dig deep for the swapchain
{
public:
	char pad_0000[176]; //0x0000
	void* m_device; //0x00B0
	char pad_00B8[8990192]; //0x00B8
	void* mSwapChain; //0x892EA8
	char pad_892EB0[2196]; //0x892EB0
};