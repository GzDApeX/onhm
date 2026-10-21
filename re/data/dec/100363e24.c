// ==== GuildInviteQuestion @ 100363e24 ====

/* GuildInviteQuestion(void*, GuildInviteData) */

void GuildInviteQuestion(int *param_1,long param_2)

{
  bool bVar1;
  
  if (*param_1 == 0x22) {
    bVar1 = true;
  }
  else {
    if (*param_1 != 0x44) goto LAB_100363e6c;
    bVar1 = false;
  }
  CGameSession::SendGuildInviteRecv
            (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(param_2 + 0x34),
             *(uint *)(param_2 + 0x30),bVar1);
LAB_100363e6c:
  *param_1 = 0x68;
  return;
}
