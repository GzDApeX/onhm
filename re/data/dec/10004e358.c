// ==== HandleEquipAppearance @ 10004e358 ====

/* CGameSession::HandleEquipAppearance(INetPacket&) */

void __thiscall CGameSession::HandleEquipAppearance(CGameSession *this,INetPacket *param_1)

{
  int iVar1;
  Hero *this_00;
  Hero *pHVar2;
  DlgCharacter *this_01;
  ulonglong uVar3;
  
  uVar3 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  this_00 = (Hero *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,uVar3);
  if ((this_00 != (Hero *)0x0) && (((**(uint **)(this_00 + 0x18) ^ 0xffffffff) & 0x20a) == 0)) {
    (**(code **)(*(long *)this_00 + 0x350))(this_00,param_1);
    if (*(long *)(this_00 + 0x80) != 0) {
      (**(code **)(*(long *)this_00 + 0x368))(this_00,*(long *)(this_00 + 0x80),0xffffffff,0,1);
    }
    pHVar2 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if (this_00 == pHVar2) {
      Hero::LoadFromCharacterStatsPacket(this_00,param_1);
      (**(code **)(*(long *)this_00 + 0x368))
                (this_00,*(undefined8 *)(this_00 + 0x8910),0xffffffff,0,1);
      if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
         (this_01 = *(DlgCharacter **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x310)
         , this_01 != (DlgCharacter *)0x0)) {
        DlgCharacter::SetWaitChangeEqOver(this_01);
      }
      iVar1 = TeachMgr::IsNeedCheckHint();
      if (iVar1 != 0) {
        TeachMgr::CheckHint(*(TeachMgr **)PTR_s_instance_100f7dbd8,0xe,(LocatableObject *)0x0);
      }
    }
    *(undefined4 *)(this_00 + 0xa4) = 0;
  }
  return;
}
