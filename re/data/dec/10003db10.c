// ==== SendBindGoldOnPlayer @ 10003db10 ====

/* CGameSession::SendBindGoldOnPlayer(unsigned long long, std::string const&) */

void __thiscall
CGameSession::SendBindGoldOnPlayer(CGameSession *this,ulonglong param_1,string *param_2)

{
  ulong uVar1;
  undefined *puVar2;
  ulong uVar3;
  character *pcVar4;
  char *pcVar5;
  size_t sVar6;
  undefined ****ppppuVar7;
  UIWaitMgr *this_00;
  WebSession *this_01;
  undefined ***local_190;
  size_t local_188;
  undefined8 local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  ulonglong local_15c [32];
  long local_58;
  
  puVar2 = PTR_s_instance_100f7db88;
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = Game::IsInGame();
  if ((uVar3 & 1) == 0) {
    if (*(long *)PTR_s_instance_100f7db80 != 0) {
      this_00 = *(UIWaitMgr **)PTR_s_instance_100f7dbe8;
      pcVar4 = (character *)
               RenderFX::Find(*(RenderFX **)(*(long *)PTR_s_instance_100f7db80 + 0x28),
                              "LGM.btnblackcover");
      UIWaitMgr::StartWait
                (this_00,0x186a2,10000000,"",pcVar4,(CallbackFuncBase *)0x0,(CallbackFuncBase *)0x0,
                 (CallbackFuncBase *)0x0,true);
    }
    this_01 = *(WebSession **)PTR_s_instance_100f7da58;
    pcVar5 = (char *)Game::GetGLLiveUid(*(Game **)puVar2);
    sVar6 = _strlen(pcVar5);
    if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar6 < 0x17) {
      local_180 = (ulonglong *)CONCAT17((char)sVar6,(undefined7)local_180);
      ppppuVar7 = &local_190;
    }
    else {
      uVar3 = (sVar6 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar3 != 0x18) {
        uVar1 = uVar3;
      }
      ppppuVar7 = operator_new(uVar1);
      local_180 = (ulonglong *)(uVar1 | 0x8000000000000000);
      local_190 = (undefined ***)ppppuVar7;
      local_188 = sVar6;
    }
    _memmove(ppppuVar7,pcVar5,sVar6);
    *(undefined1 *)((long)ppppuVar7 + sVar6) = 0;
    WebSession::SendBindTransferGoldOnCharacter(this_01,(string *)&local_190,param_1,param_2);
    if ((long)local_180 < 0) {
      operator_delete(local_190);
    }
  }
  else {
    local_178 = 0;
    local_160 = 0x31;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_190 = (undefined ***)&PTR_FUN_100e709f8;
    local_188 = 0x100;
    uStack_168 = 8;
    local_170 = 8;
    local_180 = local_15c;
    local_15c[0] = param_1;
    CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
    local_190 = (undefined ***)&PTR_FUN_100e709f8;
    if ((local_180 != (ulonglong *)0x0) && (local_180 != local_15c)) {
      operator_delete__(local_180);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_58) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
