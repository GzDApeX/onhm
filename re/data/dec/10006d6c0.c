// ==== HandleActionSlotUpdate @ 10006d6c0 ====

/* CGameSession::HandleActionSlotUpdate(INetPacket&) */

void __thiscall CGameSession::HandleActionSlotUpdate(CGameSession *this,INetPacket *param_1)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  
  uVar6 = *(ulong *)(param_1 + 0x18);
  uVar4 = uVar6 + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar5 < uVar4) {
    uVar3 = 0;
  }
  else {
    uVar3 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar7 = uVar6 + 8;
    uVar6 = uVar4;
    uVar4 = uVar7;
  }
  if (uVar5 < uVar4) {
    uVar7 = 0;
  }
  else {
    uVar7 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar6 = uVar4;
  }
  uVar4 = uVar6 + 1;
  if (uVar5 < uVar4) {
    uVar8 = 0;
    uVar4 = uVar6;
  }
  else {
    bVar1 = *(byte *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar4;
    uVar8 = (ulong)bVar1 << 0x20;
  }
  if (uVar5 < uVar4 + 2) {
    uVar4 = 0;
  }
  else {
    uVar2 = *(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
    *(ulong *)(param_1 + 0x18) = uVar4 + 2;
    uVar4 = (ulong)uVar2 << 0x30;
  }
  Hero::AddSpellToSlot(*(Hero **)(this + 0x5c0),uVar3,uVar8 | uVar7 | uVar4);
  if (((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
      (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7fc) == '\x01')) &&
     (*(ButtonSwitch **)(*(long *)PTR_s_instance_100f7db78 + 600) != (ButtonSwitch *)0x0)) {
    ButtonSwitch::RefreshSpell(*(ButtonSwitch **)(*(long *)PTR_s_instance_100f7db78 + 600));
    return;
  }
  return;
}
