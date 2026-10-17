// ==== ConvertTime @ 10007ca84 ====

/* WebSession::ConvertTime(std::string const&, int&, int&, int&, int&, int&, int&) */

void __thiscall
WebSession::ConvertTime
          (WebSession *this,string *param_1,int *param_2,int *param_3,int *param_4,int *param_5,
          int *param_6,int *param_7)

{
  int iVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  ulong uVar5;
  
  *param_7 = 0;
  *param_6 = 0;
  *param_5 = 0;
  *param_4 = 0;
  *param_3 = 0;
  *param_2 = 0;
  if ((char)param_1[0x17] < '\0') {
    uVar5 = *(ulong *)(param_1 + 8);
    pcVar2 = operator_new__(uVar5 + 1);
    param_1 = *(string **)param_1;
  }
  else {
    uVar5 = (ulong)(byte)param_1[0x17];
    pcVar2 = operator_new__(uVar5 + 1);
  }
  _strcpy(pcVar2,(char *)param_1);
  pcVar2[uVar5] = '\0';
  pcVar3 = _strchr(pcVar2,0x2d);
  if (pcVar3 != (char *)0x0) {
    *pcVar3 = '\0';
    iVar1 = _atoi(pcVar2);
    *param_2 = iVar1;
    pcVar4 = _strchr(pcVar3 + 1,0x2d);
    if (pcVar4 != (char *)0x0) {
      *pcVar4 = '\0';
      iVar1 = _atoi(pcVar3 + 1);
      *param_3 = iVar1;
      pcVar3 = _strchr(pcVar4 + 1,0x20);
      if (pcVar3 != (char *)0x0) {
        *pcVar3 = '\0';
        iVar1 = _atoi(pcVar4 + 1);
        *param_4 = iVar1;
        pcVar4 = _strchr(pcVar3 + 1,0x3a);
        if (pcVar4 != (char *)0x0) {
          *pcVar4 = '\0';
          iVar1 = _atoi(pcVar3 + 1);
          *param_5 = iVar1;
          pcVar3 = _strchr(pcVar4 + 1,0x3a);
          if (pcVar3 != (char *)0x0) {
            *pcVar3 = '\0';
            iVar1 = _atoi(pcVar4 + 1);
            *param_6 = iVar1;
            iVar1 = _atoi(pcVar3 + 1);
            *param_7 = iVar1;
            goto LAB_10007cbec;
          }
        }
      }
    }
  }
  *param_7 = 0;
  *param_6 = 0;
  *param_5 = 0;
  *param_4 = 0;
  *param_3 = 0;
  *param_2 = 0;
LAB_10007cbec:
  operator_delete__(pcVar2);
  return;
}



