// ==== SendGetTunnelList @ 10003bb88 ====

/* CGameSession::SendGetTunnelList() */

void __thiscall CGameSession::SendGetTunnelList(CGameSession *this)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  CGameSession *pCVar5;
  undefined1 **ppuVar6;
  LobbySession *this_00;
  undefined1 *local_80;
  size_t sStack_78;
  undefined8 local_70;
  CGameSession *local_68;
  size_t sStack_60;
  undefined8 local_58;
  
  ppuVar6 = &local_80;
  if (*(long *)(this + 0x11780) != 0) {
    local_68 = this + 0x11820;
    FUN_100045d44(&local_68,*(undefined8 *)(this + 0x11820));
    *(CGameSession **)(this + 0x11818) = this + 0x11820;
    *(undefined8 *)(this + 0x11828) = 0;
    *(undefined8 *)(this + 0x11820) = 0;
    this[0x117a2] = (CGameSession)0x0;
    *(undefined8 *)(this + 0x117a8) = 0;
    this_00 = *(LobbySession **)(this + 0x11780);
    pcVar3 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
    sVar4 = _strlen(pcVar3);
    if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar4 < 0x17) {
      local_58 = CONCAT17((char)sVar4,(undefined7)local_58);
      pCVar5 = (CGameSession *)&local_68;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pCVar5 = operator_new(uVar2);
      local_58 = uVar2 | 0x8000000000000000;
      local_68 = pCVar5;
      sStack_60 = sVar4;
    }
    _memmove(pCVar5,pcVar3,sVar4);
    pCVar5[sVar4] = (CGameSession)0x0;
    pcVar3 = (char *)Game::GetUdid();
    sVar4 = _strlen(pcVar3);
    if (0x7ffffffffffffff6 < sVar4) {
                    /* WARNING: Subroutine does not return */
      FUN_100009bf0();
    }
    if (sVar4 < 0x17) {
      local_70 = CONCAT17((char)sVar4,(undefined7)local_70);
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      ppuVar6 = operator_new(uVar2);
      local_70 = uVar2 | 0x8000000000000000;
      local_80 = (undefined1 *)ppuVar6;
      sStack_78 = sVar4;
    }
    _memmove(ppuVar6,pcVar3,sVar4);
    *(undefined1 *)((long)ppuVar6 + sVar4) = 0;
    LobbySession::sendGetRoomList
              (this_00,(string *)&local_68,(string *)&local_80,CallBackLobbyRoomList,this);
    if ((long)local_70 < 0) {
      operator_delete(local_80);
    }
    if ((long)local_58 < 0) {
      operator_delete(local_68);
    }
  }
  return;
}
