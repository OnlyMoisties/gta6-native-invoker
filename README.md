# GTA VI Native Invoker (PS5)

Call **GTA VI script natives** by their 64-bit hash from a PS5 plugin (`.prx`) loaded into the game, the way GTA V mod menus call natives.

| | |
|---|---|
| **Game** | GTA VI **PPSA38500, version 01.002.001 only** (handler addresses are for this build) |
| **Natives** | 6,472 hash → handler entries in `src/NativeTable.h` |
| **Names / parameters** | [gta6-native-db](https://github.com/OnlyMoisties/gta6-native-db): every native's hash, handler, name, parameters and confidence |

## Files

| File | What it is |
|---|---|
| `src/NativeInvoker.h` | The API: `Init`, `Has`, `Count`, `Call` (with `Arg` / `Run` / `Get<T>`), `Ref`, `Vec3` |
| `src/NativeInvoker.cpp` | The implementation (about 95 lines) |
| `src/NativeTable.h` | Native hash → static handler address, sorted by hash |
| `example/example.cpp` | Get the player ped, make it invincible, read its position |

## Usage

```cpp
#include "NativeInvoker.h"

NativeInvoker::Init(ebootBase);                       // once: the eboot's load base

// on the GAME thread (e.g. from a scePadReadState hook):
NativeInvoker::Call c(0x2DFE46C8D8A0DAA1ull);         // GET_PLAYER_PED
c.Arg(false);
if (c.Run()) {
    NativeInvoker::Ref me = c.Get<NativeInvoker::Ref>();
    NativeInvoker::Call(0x3BD903475A3C78C9ull).Arg(me).Arg(true).Run();   // SET_ENTITY_INVINCIBLE
}
```

- **`Arg(...)`** takes `uint64_t`, `int`, `bool`, `float`, `Ref` and `Vec3`. A `Ref` and a `Vec3` each fill **two** 8-byte slots.
- **`Run()`** returns `false` if the hash isn't in the table.
- **`Get<T>()`** reads the result: `int`, `float`, `bool` (use `& 1`), `Ref` or `Vec3`.
- **`Has(hash)`** checks a hash without calling it.

## How it works
- **Calling a handler:** each native handler takes one context: `{ u64* args; void* result; int32 argCount; u32 }`. The invoker finds the handler in the table (binary search) and calls it at `base + handler`.
- **Why the table is static:** the eboot's code is execute-only, so handlers can't be scanned at runtime. The table was built offline from the eboot.
- **Script context:** many natives expect a running script. If the calling thread has none (the TLS "current script" slot at `fs:0 - 384` is empty), the invoker briefly borrows any running script thread from the script thread map (`base + 0xE546310`) for the call. This is the `ScriptGuard` in the `.cpp`.

## Limits (important)
- **Game thread only.** Calling from your own thread can crash the game.
- **Script-owned natives:** some natives only do something for the script that owns the resource. Called from a plugin, they run but have no effect. Known examples:
  - `REQUEST_ANIM_DICT`: adds the dictionary to the calling script's resources.
  - `TASK_PLAY_ANIM`: its task event is dropped.
  - `DELETE_ENTITY`: only deletes entities the calling script owns.

  For those, call the engine function under the native instead; see the notes in gta6-native-db.
- **Arguments aren't checked.** A wrong count or type can crash. Check the parameters in gta6-native-db first.

## Building
It's plain C++17 for the PS5 (`prospero-clang`). It uses `sceKernelVirtualQuery` from `kernel.h` and has no other dependencies.

- **Logging:** optional. Define `NATIVE_INVOKER_LOG(fmt, ...)` (e.g. as a `printf`) before compiling `NativeInvoker.cpp`.
- **Other SDKs:** to build with something other than the official SDK, replace `kernel.h` and the `Readable()` helper with your SDK's equivalent.

## Using this code
You're free to use, change and build on this code. In return:
- **Give credit.** Any project that uses this code, in whole or in part, must credit XeMo and link this repository in its README.
- **Keep it public.** Projects built on this code must stay open source in a public repository.
- **Don't sell it.** Don't sell this code or anything built on it, and don't lock it behind a paywall or a key.

## Credits
- Developed by **XeMo**: [YouTube](https://www.youtube.com/@XeMoOnly) · Discord: discord.gg/J7uw733jUc · Ko-fi: ko-fi.com/xemonet

## Legal
This is an unofficial fan project, **not affiliated with, endorsed, sponsored or approved by Rockstar Games, Take-Two Interactive or Sony Interactive Entertainment**. Grand Theft Auto, GTA, PlayStation and PS5 are trademarks of their respective owners. The repository contains no game code or game files: only hashes, addresses and original code. It's for use with a copy of the game you own, in offline story mode only. It's provided as is, without warranty; use it at your own risk.
