// ==== SendReqListCharacter @ 10001cbbc ====

/* CGameSession::SendReqListCharacter() */

void __thiscall CGameSession::SendReqListCharacter(CGameSession *this)

{
  undefined *puVar1;
  character *pcVar2;
  CallbackFuncBase *pCVar3;
  long lVar4;
  undefined **local_180;
  undefined8 local_178;
  undefined1 *puStack_170;
  undefined8 local_168;
  undefined8 uStack_160;
  undefined8 local_158;
  undefined2 local_150;
  undefined1 auStack_14c [260];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  _puts("CHAR_LIST CGameSession::SendReqListCharacter");
  local_158 = 0;
  uStack_160 = 0;
  local_168 = 0;
  puStack_170 = (undefined1 *)0x0;
  local_178 = 0;
  local_150 = 0x4b;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_180 = &PTR_FUN_100e709f8;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_180);
  puVar1 = PTR_s_instance_100f7db80;
  __canPlay = 0;
  if (*(long *)PTR_s_instance_100f7db80 == 0) {
    pcVar2 = (character *)0x0;
  }
  else {
    pcVar2 = (character *)
             RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                            "LGM.btnblackcover");
    lVar4 = *(long *)(*(long *)puVar1 + 0x278);
    if (lVar4 != 0) {
      pCVar3 = operator_new(0x20);
      *(undefined ***)pCVar3 = &PTR_FUN_100e70a98;
      *(code **)(pCVar3 + 8) = DlgCreatePlayer::CallbackRequestCharacterListOutTime;
      *(undefined8 *)(pCVar3 + 0x10) = 0;
      *(long *)(pCVar3 + 0x18) = lVar4;
      goto LAB_10001ccac;
    }
  }
  pCVar3 = (CallbackFuncBase *)0x0;
LAB_10001ccac:
  UIWaitMgr::StartWait
            (*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x4b,30000,"",pcVar2,(CallbackFuncBase *)0x0,
             pCVar3,(CallbackFuncBase *)0x0,true);
  local_180 = &PTR_FUN_100e709f8;
  if ((puStack_170 != (undefined1 *)0x0) && (puStack_170 != auStack_14c)) {
    operator_delete__(puStack_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
