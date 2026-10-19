// ==== HandleSocialDelResp @ 10005fe30 ====

/* CGameSession::HandleSocialDelResp(INetPacket&) */

void __thiscall CGameSession::HandleSocialDelResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 uVar2;
  ulong uVar3;
  long lVar4;
  ulonglong unaff_x19;
  DlgFriendList *this_00;
  byte unaff_w21;
  
  uVar3 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar3 + 1;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w21 = *(byte *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar3 = uVar1;
  }
  if (uVar3 + 8 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar3);
    *(ulong *)(param_1 + 0x18) = uVar3 + 8;
  }
  if (*(Hero **)(this + 0x5c0) != (Hero *)0x0) {
    Hero::SocialDelPlayer(*(Hero **)(this + 0x5c0),unaff_x19,(bool)(unaff_w21 & 1));
    lVar4 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((lVar4 != 0) && (*(char *)(lVar4 + 0x7fc) == '\x01')) &&
       (this_00 = *(DlgFriendList **)(lVar4 + 0x410), this_00 != (DlgFriendList *)0x0)) {
      uVar2 = 0;
      if ((unaff_w21 & 1) == 0) {
        uVar2 = 2;
      }
      DlgFriendList::DeleteItem(this_00,unaff_x19,uVar2,1);
      DlgFriendList::UpdateItem(this_00);
      return;
    }
  }
  return;
}
