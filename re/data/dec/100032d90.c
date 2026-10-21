// ==== GameSessionSendGetExpiredTime @ 100032d90 ====

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* GameSessionSendGetExpiredTime() */

void GameSessionSendGetExpiredTime(void)

{
  ulong uVar1;
  ulong uVar2;
  char *pcVar3;
  size_t sVar4;
  undefined8 ***pppuVar5;
  WebSession *pWVar6;
  undefined8 **ppuStack_58;
  size_t sStack_50;
  undefined8 uStack_48;
  
  pWVar6 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar3 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar4 = _strlen(pcVar3);
  if (sVar4 < 0x7ffffffffffffff7) {
    if (sVar4 < 0x17) {
      uStack_48 = CONCAT17((char)sVar4,(undefined7)uStack_48);
      pppuVar5 = &ppuStack_58;
    }
    else {
      uVar1 = (sVar4 & 0x7ffffffffffffff8) + 8;
      uVar2 = 0x19;
      if (uVar1 != 0x18) {
        uVar2 = uVar1;
      }
      pppuVar5 = operator_new(uVar2);
      uStack_48 = uVar2 | 0x8000000000000000;
      ppuStack_58 = pppuVar5;
      sStack_50 = sVar4;
    }
    _memmove(pppuVar5,pcVar3,sVar4);
    *(undefined1 *)((long)pppuVar5 + sVar4) = 0;
    WebSession::InitGetConsumedInfo(pWVar6,&ppuStack_58,0);
    if ((long)uStack_48 < 0) {
      operator_delete(ppuStack_58);
    }
    return;
  }
                    /* WARNING: Subroutine does not return */
  FUN_100009bf0();
}
