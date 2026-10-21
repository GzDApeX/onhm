// ==== HandleAuraAvatarModel @ 10006d420 ====

/* CGameSession::HandleAuraAvatarModel(INetPacket&) */

void CGameSession::HandleAuraAvatarModel(INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  Object *this;
  Object *pOVar3;
  long *plVar4;
  long in_x1;
  ulonglong in_x8;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  uint unaff_w20;
  byte unaff_w21;
  
  uVar6 = *(ulong *)(in_x1 + 0x18);
  uVar1 = uVar6 + 8;
  uVar7 = *(ulong *)(in_x1 + 0x28);
  if (uVar1 <= uVar7) {
    in_x8 = *(ulonglong *)(*(long *)(in_x1 + 0x10) + uVar6);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  uVar1 = uVar6 + 4;
  if (uVar1 <= uVar7) {
    unaff_w20 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar6);
    *(ulong *)(in_x1 + 0x18) = uVar1;
    uVar6 = uVar1;
  }
  if (uVar6 + 1 <= uVar7) {
    unaff_w21 = *(byte *)(*(long *)(in_x1 + 0x10) + uVar6);
    *(ulong *)(in_x1 + 0x18) = uVar6 + 1;
  }
  puVar2 = PTR_s_instance_100f7dbe0;
  this = (Object *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,in_x8);
  if (this != (Object *)0x0) {
    if (((**(uint **)(this + 0x18) ^ 0xffffffff) & 0x20a) == 0) {
      if (((*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x310) != 0) &&
          (lVar5 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x310) + 0x280),
          lVar5 != 0)) && (lVar5 = *(long *)(lVar5 + 600), lVar5 != 0)) {
        *(undefined1 *)(lVar5 + 0x978) = 1;
      }
      Object::SetU32Value(this,6,unaff_w20);
      Player::PreLoadPlayerModel((Player *)this);
      Player::ReloadPlayerModel((Player *)this,-1,false);
      this[0x649] = (Object)(unaff_w21 & 1);
      pOVar3 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
      if (this == pOVar3) {
        ChangeOutward::SetHeroDisplayInfo
                  ((ChangeOutward *)&LGM::s_changeOW,unaff_w20,(bool)(unaff_w21 & 1));
        plVar4 = (long *)ObjectMgr::GetHero(*(ObjectMgr **)puVar2);
        if (plVar4[0x1122] != 0) {
          (**(code **)(*plVar4 + 0x368))(plVar4,plVar4[0x1122],0xffffffff,0,1);
        }
      }
                    /* WARNING: Could not recover jumptable at 0x00010006d59c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)(this + 0x20) + 0xf8))
                (this + 0x20,
                 *(undefined8 *)
                  (*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x138) + 0x18) + 8));
      return;
    }
    if (((**(uint **)(this + 0x18) ^ 0xffffffff) & 0x40a) == 0) {
      Object::SetU32Value(this,6,unaff_w20);
                    /* WARNING: Could not recover jumptable at 0x00010006d5d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)(*(long *)this + 0x1f8))(this);
      return;
    }
  }
  return;
}
