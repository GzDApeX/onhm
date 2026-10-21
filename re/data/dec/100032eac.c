// ==== SendGetPlayerGoldCount @ 100032eac ====

/* CGameSession::SendGetPlayerGoldCount(unsigned long long, std::string const&) */

void CGameSession::SendGetPlayerGoldCount(ulonglong param_1,string *param_2)

{
  ulong uVar1;
  undefined *puVar2;
  ulong uVar3;
  char *pcVar4;
  size_t sVar5;
  undefined ***pppuVar6;
  WebSession *pWVar7;
  undefined **local_180;
  size_t local_178;
  undefined8 local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  string *local_14c [32];
  long local_48;
  
  puVar2 = PTR_s_instance_100f7db88;
  pppuVar6 = &local_180;
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar3 = Game::IsInGame();
  if ((uVar3 & 1) == 0) {
    pWVar7 = *(WebSession **)PTR_s_instance_100f7da58;
    pcVar4 = (char *)Game::GetGLLiveUid(*(Game **)puVar2);
    sVar5 = _strlen(pcVar4);
    if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar5 < 0x17) {
      local_170 = (string **)CONCAT17((char)sVar5,(undefined7)local_170);
    }
    else {
      uVar3 = (sVar5 & 0x7ffffffffffffff8) + 8;
      uVar1 = 0x19;
      if (uVar3 != 0x18) {
        uVar1 = uVar3;
      }
      pppuVar6 = operator_new(uVar1);
      local_170 = (string **)(uVar1 | 0x8000000000000000);
      local_180 = (undefined **)pppuVar6;
      local_178 = sVar5;
    }
    _memmove(pppuVar6,pcVar4,sVar5);
    *(undefined1 *)((long)pppuVar6 + sVar5) = 0;
    WebSession::InitGetConsumedInfo(pWVar7,&local_180,0);
    if ((long)local_170 < 0) {
      operator_delete(local_180);
    }
  }
  else {
    local_168 = 0;
    local_150 = 0x27;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = 8;
    local_160 = 8;
    local_170 = local_14c;
    local_14c[0] = param_2;
    CClientSession::SendPacket((CClientSession *)param_1,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (string **)0x0) && (local_170 != local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
