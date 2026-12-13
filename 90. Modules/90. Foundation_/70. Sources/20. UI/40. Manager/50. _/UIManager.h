/* PRAGAMS */
#pragma once


#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/ArrayList.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/50. _/UI.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/40. Manager/90. Environment/UIEnvironment.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>


VERITAS_BEGIN
class UIManager
{
public:
	/* CYCLES */
	UIManager() = delete;
	static void Initialize();
	static void Update();
	static void Shutdown();


	/* UTILITIES */
	static const auto& GetFocusd() { return _focused; }
	static void SetFocused(SMART_PTRS::WeakPtr<UI> uI);
	static SMART_PTRS::WeakPtr<UI> Get(int32 idx) { return _uIs[idx]; }


private:
	/* FIELDS */
	static inline SMART_PTRS::WeakPtr<UI> _focused;
	static inline DATA_STRUCTURES::ArrayList<SMART_PTRS::UniquePtr<UI>> _uIs;
};
VERITAS_END