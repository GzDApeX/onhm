// ==== HandleBlackMarketLostBid @ 10002aec4 ====

/* CGameSession::HandleBlackMarketLostBid(INetPacket&) */

void __thiscall CGameSession::HandleBlackMarketLostBid(CGameSession *this,INetPacket *param_1)

{
  int *piVar1;
  undefined8 ****ppppuVar2;
  undefined8 ****ppppuVar3;
  int *piVar4;
  ulong uVar5;
  uint uVar6;
  ulong unaff_x19;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 ***local_160;
  ulong uStack_158;
  undefined8 local_150;
  char acStack_147 [255];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar5 = *(long *)(param_1 + 0x18) + 4;
  if (uVar5 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar5;
  }
  local_160 = (undefined8 ****)0x0;
  uStack_158 = 0;
  local_150 = 0;
  CStringManager::GetString(0x822);
  std::string::assign((char *)&local_160);
  uVar8 = 0;
  uVar7 = 0;
  _sprintf(acStack_147,"\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13");
  uVar6 = (uint)(char)local_150._7_1_;
  uVar5 = uStack_158;
  ppppuVar2 = (undefined8 ****)local_160;
  if (-1 < (int)uVar6) {
    uVar5 = (ulong)local_150._7_1_;
    ppppuVar2 = &local_160;
  }
  if (3 < (long)uVar5) {
    piVar1 = (int *)((long)ppppuVar2 + uVar5);
    ppppuVar3 = ppppuVar2;
    while (piVar4 = _memchr(ppppuVar3,0x5b,uVar5 - 3), piVar4 != (int *)0x0) {
      if (*piVar4 == 0x5d73255b) {
        if ((piVar4 != piVar1) && ((long)piVar4 - (long)ppppuVar2 != 0xffffffffffffffff)) {
          std::string::replace((ulong)&local_160,(long)piVar4 - (long)ppppuVar2,(char *)0x4);
          uVar6 = (uint)local_150._7_1_;
        }
        break;
      }
      ppppuVar3 = (undefined8 ****)((long)piVar4 + 1);
      uVar5 = (long)piVar1 - (long)ppppuVar3;
      if ((long)uVar5 < 4) break;
    }
  }
  if (*(long *)PTR_s_instance_100f7db78 != 0) {
    ppppuVar2 = (undefined8 ****)local_160;
    if (-1 < (char)uVar6) {
      ppppuVar2 = &local_160;
    }
    IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",ppppuVar2,0,0xffffffff,uVar7,
                    unaff_x19,uVar8);
    uVar6 = (uint)local_150._7_1_;
  }
  if ((uVar6 >> 7 & 1) != 0) {
    operator_delete(local_160);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
