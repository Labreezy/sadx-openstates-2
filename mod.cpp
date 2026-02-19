#include "mod.h"
#include "hooks.h"
#include "utils.h"
#include "savestate.h"
#include "amystats.h"
#include "imgui.h"
#include "imgui_impl_dx8.h"
#include "imgui_impl_win32.h"


DataPointer(IDirect3DDevice8*, Direct3D_Device, 0x03D128B0);

extern "C"
{
	static bool hasInit = false;
	static bool savestateOpen = true;

	static SaveStates* states = new SaveStates();
	static AmyStats* amyStats = new AmyStats();

	__declspec(dllexport) void __cdecl Init(const char* path, const HelperFunctions& helper_funcs)
	{
		//Hooks WndProc so we can register mouse events
		initHooks();
	}
	__declspec(dllexport) void __cdecl OnRenderSceneStart() {
		if (!hasInit) {
			IMGUI_CHECKVERSION();
			ImGui::CreateContext();
			ImGui_ImplWin32_Init(WindowHandle);
			ImGui_ImplDX8_Init(Direct3D_Device);
			
			ImGui::StyleColorsDark();
			hasInit = true;
		}
		ImGui_ImplDX8_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		ImGui::Begin("SADX Swiss Army Knif");
		ImGui::BeginTabBar("Knifs");
		renderGeneralStatsTab();
		states->RenderTab();
		amyStats->RenderTab();
		ImGui::EndTabBar();
		ImGui::End();
	}
	__declspec(dllexport) void __cdecl OnRenderSceneEnd() {
		if (!hasInit) return;
		ImGui::Render();
		ImGui_ImplDX8_RenderDrawData(ImGui::GetDrawData());
	}

	__declspec(dllexport) void __cdecl OnFrame() {
		if (IsIngame()) {
			if (CurrentCharacter == Characters_Amy) {
				amyStats->update(EntityData1Ptrs[0], CharObj2Ptrs[0]);
			}
		}
	}
	__declspec(dllexport) void __cdecl OnInput() {
		if (IsIngame() && GameState == 15) {
			for (int i = 0; i < 4; i++) {
				uint32_t buttons = 0;
				if (ControllersRaw[i].PressedButtons) {
					PrintDebug("Raw Controller index %d in use", i);
					buttons = ControllersRaw[i].PressedButtons;
				}
				else if (ControllerPointers[i]->PressedButtons) {
					PrintDebug("Controller index %d in use", i);
					buttons = ControllerPointers[i]->PressedButtons;
				}
				if (buttons & Buttons_Left) {
					states->saveToSlot();
					break;
				}
				if (buttons & Buttons_Right) {
					states->loadFromSlot();
					break;
				}
				if (buttons & Buttons_Up) {
					if (states->currentSaveState + 1 < 9)
						states->currentSaveState++;
					break;
				}
				if (buttons & Buttons_Down) {
					if (states->currentSaveState > 0)
						states->currentSaveState--;
					break;
				}
			}
			
		}
		}
	__declspec(dllexport) ModInfo SADXModInfo = { ModLoaderVer };
}