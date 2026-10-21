// ==== HandleSwitchTarget @ 100020e28 ====

/* CGameSession::HandleSwitchTarget(INetPacket&) */

void __thiscall CGameSession::HandleSwitchTarget(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  Hero *this_00;
  ulonglong unaff_x19;
  
  uVar1 = *(long *)(param_1 + 0x18) + 8;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Hero *)0x0) {
    Hero::ChangeHeroTarget(this_00,unaff_x19,60.0,true,false,false,false);
    return;
  }
  return;
}
