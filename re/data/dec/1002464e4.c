// ==== SendUseItemCallback @ 1002464e4 ====

/* DlgItemInfo::SendUseItemCallback(void*, int, unsigned long long, SpellCastTarget&) */

void __thiscall
DlgItemInfo::SendUseItemCallback
          (DlgItemInfo *this,void *param_1,int param_2,ulonglong param_3,SpellCastTarget *param_4)

{
  if (*(int *)param_1 == 2) {
    CGameSession::SendUseItem(*(CGameSession **)PTR_s_instance_100f7da70,param_2,param_3,param_4);
    return;
  }
  return;
}
