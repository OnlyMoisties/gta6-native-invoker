// Minimal use of the native invoker from a plugin's game-thread tick (e.g. a pad-read hook).
#include "NativeInvoker.h"

void OnPluginStart(uint64_t ebootBase)
{
	NativeInvoker::Init(ebootBase);                 // eboot load base of PPSA38500 01.002.001
}

void OnGameThreadTick()
{
	// GET_PLAYER_PED(0 = local player) -> 16-byte entity ref
	NativeInvoker::Call ped(0x2DFE46C8D8A0DAA1ull);
	ped.Arg(false);
	if (!ped.Run()) return;                         // false = hash not in the table
	NativeInvoker::Ref me = ped.Get<NativeInvoker::Ref>();
	if (!me.Valid()) return;

	// SET_ENTITY_INVINCIBLE(entity, toggle)
	NativeInvoker::Call god(0x3BD903475A3C78C9ull);
	god.Arg(me).Arg(true).Run();

	// GET_ENTITY_COORDS(entity, alive) -> Vector3
	NativeInvoker::Call pos(0x6C660BB25792A0F9ull);
	pos.Arg(me).Arg(true).Run();
	NativeInvoker::Vec3 p = pos.Get<NativeInvoker::Vec3>();
	(void)p;
}
