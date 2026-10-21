// ==== LoadPVPModeForWatchPlayer @ 10017523c ====

/* CArena::LoadPVPModeForWatchPlayer(INetPacket&) */

void __thiscall CArena::LoadPVPModeForWatchPlayer(CArena *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  ulong uVar3;
  ulong uVar4;
  
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  uVar2 = *(long *)(param_1 + 0x18) + 8;
  if (uVar4 < uVar1) {
    uVar2 = uVar1;
  }
  uVar3 = uVar2 + 4;
  if (uVar4 < uVar2) {
    uVar3 = uVar2;
  }
  if ((uVar1 <= uVar4 || uVar2 <= uVar4) || uVar3 <= uVar4) {
    if (uVar4 < uVar2) {
      uVar2 = uVar1;
    }
    if (uVar4 < uVar3) {
      uVar3 = uVar2;
    }
    *(ulong *)(param_1 + 0x18) = uVar3;
  }
  FUN_100175024(this + 0xf8);
  return;
}
