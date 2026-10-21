// ==== SetVIPType @ 100321588 ====

/* DlgVIPDesc::SetVIPType(int) */

void __thiscall DlgVIPDesc::SetVIPType(DlgVIPDesc *this,int param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  
  *(int *)(this + 600) = param_1;
  if (param_1 == 1) {
    iVar3 = 0x871;
    iVar1 = 0x86f;
  }
  else {
    if (param_1 != 2) {
      return;
    }
    iVar3 = 0x872;
    iVar1 = 0x870;
  }
  pcVar2 = (char *)CStringManager::GetString(iVar1);
  iVar1 = CStringManager::GetString(iVar3);
  SetDesc((char *)this,pcVar2,iVar1);
  return;
}
