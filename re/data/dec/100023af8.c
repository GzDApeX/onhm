// ==== HandleKicked @ 100023af8 ====

/* CGameSession::HandleKicked(INetPacket&) */

void __thiscall CGameSession::HandleKicked(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  bool bVar2;
  long lVar3;
  char *pcVar4;
  uint uVar5;
  ulong unaff_x19;
  undefined1 local_158;
  undefined7 uStack_157;
  char local_141;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 local_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined7 uStack_58;
  undefined1 local_51;
  undefined7 uStack_50;
  undefined8 uStack_49;
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  uStack_49 = 0;
  uStack_50 = 0;
  uStack_68 = 0;
  local_70 = 0;
  uStack_58 = 0;
  local_51 = 0;
  uStack_60 = 0;
  uStack_88 = 0;
  local_90 = 0;
  uStack_78 = 0;
  uStack_80 = 0;
  uStack_a8 = 0;
  local_b0 = 0;
  uStack_98 = 0;
  uStack_a0 = 0;
  uStack_c8 = 0;
  local_d0 = 0;
  uStack_b8 = 0;
  uStack_c0 = 0;
  uStack_e8 = 0;
  local_f0 = 0;
  uStack_d8 = 0;
  uStack_e0 = 0;
  uStack_108 = 0;
  local_110 = 0;
  uStack_f8 = 0;
  uStack_100 = 0;
  uStack_128 = 0;
  local_130 = 0;
  uStack_118 = 0;
  uStack_120 = 0;
  uStack_138 = 0;
  local_140 = 0;
  GetSafeErrorMessage(unaff_x19,&local_140,0xff);
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 == 0) {
    this[0x5c8] = (CGameSession)0x0;
  }
  uVar5 = (uint)unaff_x19;
  if (uVar5 - 0x3107 < 0xfffffffe) {
    this[0x5c8] = (CGameSession)0x0;
  }
  if ((uVar5 - 0x3104 < 4) || (uVar5 == 0x3102)) {
    local_141 = '\0';
    local_158 = 0;
    WebLog(this,3,unaff_x19,&local_158,0);
    if (local_141 < '\0') {
      operator_delete((void *)CONCAT71(uStack_157,local_158));
    }
  }
  this[0x5ca] = (CGameSession)0x1;
  CClientSession::IsConnectionOk((CClientSession *)this);
  if (uVar5 - 0x3105 < 2) {
    if (((byte)this[0x5c8] & 1) != 0) goto LAB_100023cec;
LAB_100023c68:
    bVar2 = false;
  }
  else {
    if (uVar5 != 0x3103) goto LAB_100023c68;
    InvalidateRuntimeCredentials((char *)this);
    if ((*(long *)PTR_s_instance_100f7db80 != 0) &&
       (pcVar4 = *(char **)(*(long *)PTR_s_instance_100f7db80 + 600), pcVar4 != (char *)0x0)) {
      DlgLogin::InvalidateRuntimeGameSession(pcVar4);
    }
    bVar2 = true;
  }
  if (*(STOREM **)PTR_s_instance_100f7dba0 != (STOREM *)0x0) {
    STOREM::CloseAllDlg(*(STOREM **)PTR_s_instance_100f7dba0);
  }
  if (*(IGM **)PTR_s_instance_100f7db78 == (IGM *)0x0) {
    if (*(LGM **)PTR_s_instance_100f7db80 == (LGM *)0x0) {
      LGM::s_msgDelay = 2;
      if (!bVar2) {
        LGM::s_msgDelay = uVar5 * 0x10000 + 1;
      }
      Game::SetLogout(*(Game **)PTR_s_instance_100f7db88);
    }
    else {
      LGM::ReceivePlayerKicked(*(LGM **)PTR_s_instance_100f7db80,bVar2,uVar5);
    }
  }
  else {
    IGM::ReceivePlayerKicked(*(IGM **)PTR_s_instance_100f7db78,bVar2,uVar5);
  }
LAB_100023cec:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_38) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
