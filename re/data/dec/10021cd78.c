// ==== MsgBoxCallBack_AddFriend @ 10021cd78 ====

/* DlgFriendList::MsgBoxCallBack_AddFriend(void*, std::string, bool) */

void DlgFriendList::MsgBoxCallBack_AddFriend(undefined8 param_1,int *param_2,undefined8 *param_3)

{
  CGameSession *pCVar1;
  void *local_40;
  undefined8 uStack_38;
  long local_30;
  
  if ((param_2 != (int *)0x0) && (*param_2 == 2)) {
    pCVar1 = *(CGameSession **)PTR_s_instance_100f7da70;
    if (*(char *)((long)param_3 + 0x17) < '\0') {
      FUN_10000f614(&local_40,*param_3,param_3[1]);
    }
    else {
      uStack_38 = param_3[1];
      local_40 = (void *)*param_3;
      local_30 = param_3[2];
    }
    CGameSession::SendSocialAddByName(pCVar1,&local_40,1);
    if (local_30 < 0) {
      operator_delete(local_40);
    }
  }
  return;
}
