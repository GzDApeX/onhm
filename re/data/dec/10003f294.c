// ==== RefreshCharacterList @ 10003f294 ====

/* CGameSession::RefreshCharacterList() */

void __thiscall CGameSession::RefreshCharacterList(CGameSession *this)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ***pppuVar5;
  WebSession *this_00;
  undefined8 **local_58;
  size_t sStack_50;
  undefined8 local_48;
  
  if (*(int *)(this + 0x117a4) != 1) {
    SendReqListCharacter(this);
    return;
  }
  this[0x118f8] = (CGameSession)0x1;
  ReCreateLobbySession(this,false);
  this_00 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar3 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar4 = _strlen(pcVar3);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      local_48 = CONCAT17((char)sVar4,(undefined7)local_48);
      pppuVar5 = &local_58;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar5 = operator_new(uVar2);
      local_48 = uVar2 | 0x8000000000000000;
      local_58 = pppuVar5;
      sStack_50 = sVar4;
    }
    _memmove(pppuVar5,pcVar3,sVar4);
    *(undefined1 *)((long)pppuVar5 + sVar4) = 0;
    WebSession::InitGetCharacterList(this_00,(string *)&local_58);
    if ((long)local_48 < 0) {
      operator_delete(local_58);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}
