// ==== GetErrorCode @ 10007c8cc ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WebSession::GetErrorCode(XPlayerLib::GLXEvent&) */

int __thiscall WebSession::GetErrorCode(WebSession *this,GLXEvent *param_1)

{
  int iVar1;
  ulong uVar2;
  uint3 uVar3;
  int iVar4;
  GLXEvent *pGVar5;
  char cVar6;
  char cVar7;
  uint uVar8;
  uint uVar9;
  
  if ((*(int *)(param_1 + 0x68) == 1) && (*(int *)(param_1 + 0x10) != 0)) {
    return *(int *)(param_1 + 0x10) + 50000;
  }
  if (*(int *)(param_1 + 8) != 0) {
    return *(int *)(param_1 + 8) + 40000;
  }
  pGVar5 = param_1 + 0x38;
  if ((char)param_1[0x4f] < '\0') {
    if (*(long *)(param_1 + 0x40) != 0) {
      pGVar5 = *(GLXEvent **)pGVar5;
      goto LAB_10007c92c;
    }
  }
  else if (param_1[0x4f] != (GLXEvent)0x0) {
LAB_10007c92c:
    iVar4 = _atoi((char *)pGVar5);
    goto LAB_10007c938;
  }
  iVar4 = 0;
LAB_10007c938:
  uVar2 = CONCAT17((char)((uint)iVar4 >> 0x18),
                   CONCAT16((char)((uint)iVar4 >> 0x10),
                            CONCAT15((char)((uint)iVar4 >> 8),CONCAT14((char)iVar4,iVar4)))) &
          DAT_100d099a8;
  uVar8 = (uint)uVar2;
  cVar6 = -(0x130 < uVar8);
  uVar9 = (uint)(uVar2 >> 0x20);
  cVar7 = -(500 < uVar9);
  uVar3 = CONCAT12(cVar7,CONCAT11(cVar6,-(iVar4 != 0))) ^
          CONCAT12(cVar7,CONCAT11(cVar6,-(iVar4 != 0))) ^
          CONCAT12(-(uVar9 == 500),CONCAT11(-(uVar8 == 0x130),-(iVar4 == 0)));
  uVar2 = CONCAT17(-((char)((char)(uVar3 >> 0x10) << 7) < '\0'),
                   CONCAT16(-((char)((char)(uVar3 >> 8) << 7) < '\0'),
                            CONCAT15(-((char)((char)uVar3 << 7) < '\0'),
                                     CONCAT14(-((char)((iVar4 - 0x12dU < 2) * -0x80) < '\0'),
                                              CONCAT13(-((char)(((uint)(iVar4 + (int)((ulong)
                                                  _UNK_100d09988 >> 0x20)) <
                                                  (uint)((ulong)_UNK_100d09998 >> 0x20)) * -0x80) <
                                                  '\0'),CONCAT12(-((char)(((uint)(iVar4 + (int)
                                                  _UNK_100d09988) < (uint)_UNK_100d09998) * -0x80) <
                                                  '\0'),CONCAT11(-((char)(((uint)(iVar4 + (int)((
                                                  ulong)_DAT_100d09980 >> 0x20)) <
                                                  (uint)((ulong)_DAT_100d09990 >> 0x20)) * -0x80) <
                                                  '\0'),-((char)(((uint)(iVar4 + (int)_DAT_100d09980
                                                                        ) < (uint)_DAT_100d09990) *
                                                                -0x80) < '\0')))))))) &
          DAT_100d099b0;
  if ((char)((char)uVar2 + (char)(uVar2 >> 8) + (char)(uVar2 >> 0x10) + (char)(uVar2 >> 0x18) +
             (char)(uVar2 >> 0x20) + (char)(uVar2 >> 0x28) + (char)(uVar2 >> 0x30) +
            (char)(uVar2 >> 0x38)) == '\0') {
    iVar4 = -1;
  }
  iVar1 = 0;
  if (iVar4 != 0) {
    iVar1 = iVar4 + 50000;
  }
  return iVar1;
}
