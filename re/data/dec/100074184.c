// ==== HandleUnlockCharacterSlot @ 100074184 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WebSession::HandleUnlockCharacterSlot(XPlayerLib::EventDispatcher&, XPlayerLib::GLXEvent&) */

void __thiscall
WebSession::HandleUnlockCharacterSlot(WebSession *this,EventDispatcher *param_1,GLXEvent *param_2)

{
  ulong uVar1;
  uint3 uVar2;
  int iVar3;
  undefined8 uVar4;
  GLXEvent *pGVar5;
  long lVar6;
  char cVar7;
  char cVar8;
  uint uVar9;
  uint uVar10;
  
  iVar3 = *(int *)(param_2 + 8);
  if (iVar3 - 2U < 3) {
    InitUnlockCharacterSlot(this,(string *)(*(long *)(this + 0x40) + 0x18));
    return;
  }
  uVar4 = GetErrorCode(this,param_2);
  if (iVar3 != 0) {
    return;
  }
  pGVar5 = param_2 + 0x38;
  if ((char)param_2[0x4f] < '\0') {
    if (*(long *)(param_2 + 0x40) != 0) {
      pGVar5 = *(GLXEvent **)pGVar5;
      goto LAB_1000741fc;
    }
  }
  else if (param_2[0x4f] != (GLXEvent)0x0) {
LAB_1000741fc:
    iVar3 = _atoi((char *)pGVar5);
    goto LAB_100074218;
  }
  iVar3 = 0;
LAB_100074218:
  uVar1 = CONCAT17((char)((uint)iVar3 >> 0x18),
                   CONCAT16((char)((uint)iVar3 >> 0x10),
                            CONCAT15((char)((uint)iVar3 >> 8),CONCAT14((char)iVar3,iVar3)))) &
          DAT_100d099a8;
  uVar9 = (uint)uVar1;
  cVar7 = -(0x130 < uVar9);
  uVar10 = (uint)(uVar1 >> 0x20);
  cVar8 = -(500 < uVar10);
  uVar2 = CONCAT12(cVar8,CONCAT11(cVar7,-(iVar3 != 0))) ^
          CONCAT12(cVar8,CONCAT11(cVar7,-(iVar3 != 0))) ^
          CONCAT12(-(uVar10 == 500),CONCAT11(-(uVar9 == 0x130),-(iVar3 == 0)));
  uVar1 = CONCAT17(-((char)((char)(uVar2 >> 0x10) << 7) < '\0'),
                   CONCAT16(-((char)((char)(uVar2 >> 8) << 7) < '\0'),
                            CONCAT15(-((char)((char)uVar2 << 7) < '\0'),
                                     CONCAT14(-((char)((iVar3 - 0x12dU < 2) * -0x80) < '\0'),
                                              CONCAT13(-((char)(((uint)(iVar3 + (int)((ulong)
                                                  _UNK_100d09988 >> 0x20)) <
                                                  (uint)((ulong)_UNK_100d09998 >> 0x20)) * -0x80) <
                                                  '\0'),CONCAT12(-((char)(((uint)(iVar3 + (int)
                                                  _UNK_100d09988) < (uint)_UNK_100d09998) * -0x80) <
                                                  '\0'),CONCAT11(-((char)(((uint)(iVar3 + (int)((
                                                  ulong)_DAT_100d09980 >> 0x20)) <
                                                  (uint)((ulong)_DAT_100d09990 >> 0x20)) * -0x80) <
                                                  '\0'),-((char)(((uint)(iVar3 + (int)_DAT_100d09980
                                                                        ) < (uint)_DAT_100d09990) *
                                                                -0x80) < '\0')))))))) &
          DAT_100d099b0;
  if ((char)((char)uVar1 + (char)(uVar1 >> 8) + (char)(uVar1 >> 0x10) + (char)(uVar1 >> 0x18) +
             (char)(uVar1 >> 0x20) + (char)(uVar1 >> 0x28) + (char)(uVar1 >> 0x30) +
            (char)(uVar1 >> 0x38)) == '\0') {
    iVar3 = -1;
  }
  if (iVar3 == 0xda) {
    lVar6 = FUN_10007cca8(uVar4);
    if (*(DlgStore **)(lVar6 + 0x240) != (DlgStore *)0x0) {
      DlgStore::ShowMsgToOpenStore(*(DlgStore **)(lVar6 + 0x240),0,2);
      return;
    }
  }
  else if (iVar3 == 0) {
    DlgStore::s_heroStone = *(undefined4 *)(param_2 + 0x6c);
    DlgBase::g_arrIsDataGot = 1;
    if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) != 0) &&
       (*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) + 0x278) != 0)) {
      DlgCreatePlayer::UnLockLastCharacter();
      return;
    }
  }
  else if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) != 0) &&
          (lVar6 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x180) + 0x278),
          lVar6 != 0)) {
    DlgCreatePlayer::UnlockLastCharacterFailedWithError((int)lVar6);
    return;
  }
  return;
}
