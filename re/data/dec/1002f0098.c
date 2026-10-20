// ==== Show @ 1002f0098 ====

/* DlgSummon::Show(bool, bool) */

void __thiscall DlgSummon::Show(DlgSummon *this,bool param_1,bool param_2)

{
  undefined *puVar1;
  int iVar2;
  long lVar3;
  char *pcVar4;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  lVar3 = ObjectMgr::GetStaticObject
                    (*(ObjectMgr **)PTR_s_instance_100f7dbe0,*(ulonglong *)(this + 0xd8));
  if (lVar3 == 0) {
    param_1 = false;
  }
  else {
    if (*(int *)(lVar3 + 0x64c) != 0x69) {
      return;
    }
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
    if (*(long *)(lVar3 + 0x8918) == 0) {
      pcVar4 = (char *)CStringManager::GetString(0x53d);
      Hero::ReportError(pcVar4,0);
      return;
    }
    if (param_1) {
      iVar2 = _InitList(this);
      if (iVar2 == 0) {
        return;
      }
      _ForceClearSummoned(this);
    }
  }
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}
