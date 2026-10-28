// ==== Update @ 100263664 ====

/* DlgPersonalLoot::Update(int) */

void __thiscall DlgPersonalLoot::Update(DlgPersonalLoot *this,int param_1)

{
  undefined8 *puVar1;
  int iVar2;
  long *plVar3;
  LocatableObject *this_00;
  ulonglong uVar4;
  LocatableObject *pLVar5;
  ulong uVar6;
  ObjectServer *this_01;
  float fVar7;
  undefined2 local_68 [4];
  undefined1 local_60;
  undefined1 local_50 [8];
  int iStack_48;
  undefined8 *local_40;
  uint local_38;
  
  PersonalLoot::Tick(param_1);
  if (*(character **)(this + 8) != (character *)0x0) {
    plVar3 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)(this + 0x60) + 0x20),"btnClose",
                                    *(character **)(this + 8));
    if (plVar3 != (long *)0x0) {
      local_50._0_2_ = 1;
      gameswf::tu_string::resize((tu_string *)local_50,7);
      puVar1 = local_40;
      if (local_50[0] != (tu_string)0xff) {
        puVar1 = (undefined8 *)(local_50 + 1);
      }
      *puVar1 = 0x64656c62616e65;
      local_38 = local_38 & 0xfe000000 | 0xffffff;
      local_60 = PersonalLoot::CanClose();
      local_68[0] = 0x100;
      (**(code **)(*plVar3 + 0x38))(plVar3,local_50,local_68);
      gameswf::as_value::drop_refs((as_value *)local_68);
      if (local_50[0] == (tu_string)0xff) {
        gameswf::free_internal(local_40,(long)iStack_48);
      }
    }
    if ((*(long *)(this + 8) != 0) &&
       (iVar2 = (**(code **)(*(long *)this + 0xa0))(this), iVar2 != 0)) {
      if (this[0xc34] != (DlgPersonalLoot)0x1) {
        this_00 = (LocatableObject *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        this_01 = *(ObjectServer **)PTR_s_instance_100f7daa0;
        uVar4 = PersonalLoot::Current();
        pLVar5 = (LocatableObject *)ObjectServer::GetUnit(this_01,uVar4);
        if ((((this_00 == (LocatableObject *)0x0) ||
             (uVar6 = (**(code **)(*(long *)this_00 + 0x240))(this_00), (uVar6 & 1) != 0)) ||
            (pLVar5 == (LocatableObject *)0x0)) ||
           (((iVar2 = (**(code **)(*(long *)pLVar5 + 0x240))(pLVar5), iVar2 == 0 ||
             (((byte)pLVar5[0xe0] & 1) != 0)) ||
            (fVar7 = (float)LocatableObject::GetDistanceFrom(this_00,pLVar5), 10.0 <= fVar7)))) {
          (**(code **)(*(long *)this + 0x88))(this,0,1);
          return;
        }
      }
      Layout(this);
    }
  }
  return;
}
