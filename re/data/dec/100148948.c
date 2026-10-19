// ==== LoadMemberByPacket @ 100148948 ====

/* WARNING: Type propagation algorithm not settling */
/* Team::LoadMemberByPacket(INetPacket&) */

undefined8 Team::LoadMemberByPacket(INetPacket *param_1)

{
  INetPacket *pIVar1;
  char *pcVar2;
  INetPacket *pIVar3;
  ulong *puVar4;
  INetPacket *pIVar5;
  INetPacket *pIVar6;
  ulong uVar7;
  ulong local_1d8;
  void *local_1d0;
  undefined8 uStack_1c8;
  long lStack_1c0;
  void *local_1b8;
  undefined8 local_1b0;
  long lStack_1a8;
  undefined8 local_1a0;
  undefined8 uStack_198;
  undefined8 local_190;
  undefined8 uStack_188;
  undefined8 local_180;
  undefined4 local_178;
  undefined4 local_174;
  undefined4 uStack_170;
  undefined8 uStack_16c;
  ulong *local_160;
  ulong **ppuStack_158;
  ulong *local_150;
  INetPacket *pIStack_148;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_180 = 0;
  local_178 = 0;
  uStack_1c8 = 0;
  local_1d0 = (void *)0x0;
  local_1b8 = (void *)0x0;
  lStack_1c0 = 0;
  lStack_1a8 = 0;
  local_1b0 = 0;
  FUN_100147914(&local_1d8);
  pIVar6 = param_1 + 0x38;
  pIVar3 = *(INetPacket **)pIVar6;
  pIVar5 = pIVar3;
joined_r0x0001001489a0:
  do {
    if (pIVar5 == (INetPacket *)0x0) {
LAB_1001489e8:
      pIStack_148 = param_1 + 0x48;
      local_160 = *(ulong **)(param_1 + 0x50);
      ppuStack_158 = &local_160;
      local_150 = &local_1d8;
      if (local_160 < *(ulong **)(param_1 + 0x58)) {
        *local_160 = local_1d8;
        puVar4 = local_160 + 1;
      }
      else {
        FUN_100015a00(&ppuStack_158);
        puVar4 = local_160;
      }
      *(ulong **)(param_1 + 0x50) = puVar4;
      pIVar3 = *(INetPacket **)(param_1 + 0x38);
      uVar7 = local_1d8;
joined_r0x0001001489e0:
      do {
        pIVar5 = pIVar6;
        if (pIVar3 == (INetPacket *)0x0) {
LAB_100148a58:
          local_1d8 = uVar7;
          pIVar1 = operator_new(0xa0);
          *(ulong *)(pIVar1 + 0x20) = uVar7;
          *(undefined8 *)(pIVar1 + 0x30) = 0;
          *(undefined8 *)(pIVar1 + 0x28) = 0;
          *(undefined8 *)(pIVar1 + 0x40) = 0;
          *(undefined8 *)(pIVar1 + 0x38) = 0;
          *(undefined8 *)(pIVar1 + 0x50) = 0;
          *(undefined8 *)(pIVar1 + 0x48) = 0;
          *(undefined8 *)(pIVar1 + 0x60) = 0;
          *(undefined8 *)(pIVar1 + 0x58) = 0;
          *(undefined8 *)(pIVar1 + 0x70) = 0;
          *(undefined8 *)(pIVar1 + 0x68) = 0;
          *(undefined8 *)(pIVar1 + 0x80) = 0;
          *(undefined8 *)(pIVar1 + 0x78) = 0;
          *(undefined8 *)(pIVar1 + 0x90) = 0;
          *(undefined8 *)(pIVar1 + 0x88) = 0;
          *(undefined8 *)(pIVar1 + 0x98) = 0;
          *(undefined8 *)pIVar1 = 0;
          *(undefined8 *)(pIVar1 + 8) = 0;
          *(INetPacket **)(pIVar1 + 0x10) = pIVar5;
          *(INetPacket **)pIVar6 = pIVar1;
          if (**(long **)(param_1 + 0x30) != 0) {
            *(long *)(param_1 + 0x30) = **(long **)(param_1 + 0x30);
          }
          FUN_10000b484(*(undefined8 *)(param_1 + 0x38),pIVar1);
          *(long *)(param_1 + 0x40) = *(long *)(param_1 + 0x40) + 1;
          uVar7 = local_1d8;
LAB_100148acc:
          *(ulong *)(pIVar1 + 0x28) = uVar7;
          std::string::operator=((string *)(pIVar1 + 0x30),(string *)&local_1d0);
          std::string::operator=((string *)(pIVar1 + 0x48),(string *)&local_1b8);
          *(undefined8 *)(pIVar1 + 0x68) = uStack_198;
          *(undefined8 *)(pIVar1 + 0x60) = local_1a0;
          *(undefined8 *)(pIVar1 + 0x78) = uStack_188;
          *(undefined8 *)(pIVar1 + 0x70) = local_190;
          *(ulong *)(pIVar1 + 0x88) = CONCAT44(local_174,local_178);
          *(undefined8 *)(pIVar1 + 0x80) = local_180;
          *(undefined8 *)(pIVar1 + 0x94) = uStack_16c;
          *(ulong *)(pIVar1 + 0x8c) = CONCAT44(uStack_170,local_174);
          *(int *)param_1 = (int)*(undefined8 *)(param_1 + 0x40);
          pcVar2 = (char *)CStringManager::GetString(0x4dc);
          _snprintf((char *)&ppuStack_158,0xff,pcVar2);
          if (*(long *)PTR_s_instance_100f7db78 != 0) {
            IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",&ppuStack_158,0,0xffffffff
                           );
          }
          if (lStack_1a8 < 0) {
            operator_delete(local_1b8);
          }
          if (lStack_1c0 < 0) {
            operator_delete(local_1d0);
          }
          if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
            ___stack_chk_fail();
          }
          return 1;
        }
        while (pIVar1 = pIVar3, *(ulong *)(pIVar1 + 0x20) <= uVar7) {
          if (uVar7 <= *(ulong *)(pIVar1 + 0x20)) goto LAB_100148acc;
          pIVar3 = *(INetPacket **)(pIVar1 + 8);
          if (*(INetPacket **)(pIVar1 + 8) == (INetPacket *)0x0) {
            pIVar6 = pIVar1 + 8;
            pIVar5 = pIVar1;
            goto LAB_100148a58;
          }
        }
        pIVar3 = *(INetPacket **)pIVar1;
        pIVar6 = pIVar1;
      } while( true );
    }
    if (local_1d8 < *(ulong *)(pIVar5 + 0x20)) {
      pIVar5 = *(INetPacket **)pIVar5;
      goto joined_r0x0001001489a0;
    }
    if (local_1d8 <= *(ulong *)(pIVar5 + 0x20)) {
      uVar7 = local_1d8;
      if (pIVar5 != pIVar6) goto joined_r0x0001001489e0;
      goto LAB_1001489e8;
    }
    pIVar5 = *(INetPacket **)(pIVar5 + 8);
  } while( true );
}
