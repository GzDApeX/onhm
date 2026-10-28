// ==== StartMenuInteractive @ 100313458 ====

/* DlgTopBar::StartMenuInteractive() */

void __thiscall DlgTopBar::StartMenuInteractive(DlgTopBar *this)

{
  undefined *puVar1;
  uint uVar2;
  Unit *this_00;
  Object *this_01;
  Hero *this_02;
  int iVar3;
  long lVar4;
  
  puVar1 = PTR_s_instance_100f7dbe0;
  lVar4 = *(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 0x240) + 8);
  if ((lVar4 != 0) && ((*(byte *)(lVar4 + 0x103) & 1) == 0)) {
                    /* WARNING: Could not recover jumptable at 0x000100313500. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*(long *)this + 0x88))(this,0,1);
    return;
  }
  this_00 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  this_01 = (Object *)Unit::GetTarget(this_00);
  if (this_01 == (Object *)0x0) {
    return;
  }
  if (((**(uint **)(this_01 + 0x18) ^ 0xffffffff) & 10) != 0) {
    return;
  }
  iVar3 = *(int *)(this + 0x33c);
  if (iVar3 < 0) {
    if (((**(uint **)(this_01 + 0x18) ^ 0xffffffff) & 0x40a) != 0) goto LAB_100313558;
    uVar2 = (**(code **)(*(long *)this_01 + 0x310))();
    if ((uVar2 & 0xfffffffc) == 4) {
      this_02 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
      Hero::SendGetQuests(this_02,this_01,0);
      return;
    }
    iVar3 = *(int *)(this + 0x33c);
    if (iVar3 < 0) goto LAB_100313558;
  }
  if (*(long *)(this_01 + 8) == *(long *)(this + 0x330)) {
    _DoInteractive((DlgTopBar *)this_01,iVar3);
    *(undefined4 *)(this + 0x33c) = 0xffffffff;
    return;
  }
LAB_100313558:
  if (this[0x329] == (DlgTopBar)0x1) {
    if (*(long *)(this + 0x330) == *(long *)(this_01 + 8)) {
      return;
    }
    *(undefined4 *)(this + 0x33c) = 0xffffffff;
    *(undefined8 *)(this + 0x330) = 0;
    DisplayTargetName(this);
  }
  UpdateItem(this);
  return;
}
