// ==== HandleLeaveLocalChannel @ 1000419f0 ====

/* CGameSession::HandleLeaveLocalChannel(INetPacket&) */

void __thiscall CGameSession::HandleLeaveLocalChannel(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  void *pvVar3;
  char *pcVar5;
  ulong uVar6;
  ZoneMgr *this_00;
  uint uVar7;
  ulong uVar8;
  int local_2b0 [74];
  undefined8 ****local_188 [2];
  char local_171;
  char ****local_170;
  undefined8 uStack_168;
  undefined8 local_160;
  char acStack_158 [256];
  long local_58;
  char *****pppppcVar4;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uStack_168 = 0;
  uVar1 = *(ulong *)(param_1 + 0x18) + 1;
  uVar8 = *(ulong *)(param_1 + 0x28);
  uVar6 = *(ulong *)(param_1 + 0x18);
  if (uVar1 <= uVar8) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  uVar1 = uVar6 + 2;
  if (uVar8 < uVar1) {
    uVar7 = 0;
    local_170 = (char ****)0x0;
    local_160 = 0;
    pppppcVar4 = &local_170;
  }
  else {
    uVar6 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar6);
    *(ulong *)(param_1 + 0x18) = uVar1;
    local_170 = (char ****)0x0;
    local_160 = 0;
    if ((uVar6 == 0) || (uVar8 - uVar1 < uVar6)) {
      uVar7 = 0;
      pppppcVar4 = &local_170;
    }
    else {
      pvVar3 = operator_new__(uVar6);
      if (uVar1 + uVar6 <= uVar8) {
        _memcpy(pvVar3,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar6);
        *(ulong *)(param_1 + 0x18) = uVar1 + uVar6;
      }
      std::string::append((char *)&local_170,(ulong)pvVar3);
      operator_delete__(pvVar3);
      uVar7 = (uint)(char)local_160._7_1_;
      pppppcVar4 = (char *****)local_170;
      if (-1 < (int)uVar7) {
        pppppcVar4 = &local_170;
      }
    }
  }
  uVar2 = _atoi((char *)pppppcVar4);
  this_00 = *(ZoneMgr **)PTR_s_instance_100f7dbc0;
  if (this_00 != (ZoneMgr *)0x0 && 0 < (int)uVar2) {
    FUN_1000459c4(local_2b0);
    ZoneMgr::GetZoneByID(this_00,uVar2,(Zone *)local_2b0);
    if (local_2b0[0] != 0) {
      pcVar5 = (char *)CStringManager::GetString(0x209c);
      _sprintf(acStack_158,pcVar5);
      if (*(long *)PTR_s_instance_100f7db78 != 0) {
        if (-1 < local_171) {
          local_188[0] = local_188;
        }
        IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",acStack_158,local_188[0],
                        0xffffffff);
      }
    }
    FUN_1000458e8(local_2b0);
    uVar7 = (uint)local_160._7_1_;
  }
  if ((uVar7 >> 7 & 1) != 0) {
    operator_delete(local_170);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
