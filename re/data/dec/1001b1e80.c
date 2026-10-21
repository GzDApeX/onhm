// ==== UpdateTitle @ 1001b1e80 ====

/* DlgAchievement::UpdateTitle() */

void __thiscall DlgAchievement::UpdateTitle(DlgAchievement *this)

{
  undefined8 ***pppuVar1;
  int iVar2;
  int iVar3;
  undefined *puVar4;
  long lVar5;
  undefined8 **local_48;
  undefined8 uStack_40;
  long local_38;
  
  puVar4 = PTR_s_instance_100f7dbe0;
  local_48 = (undefined8 ***)0x0;
  uStack_40 = 0;
  local_38 = 0;
  if ((*(ObjectMgr **)PTR_s_instance_100f7dbe0 != (ObjectMgr *)0x0) &&
     (lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar5 != 0)) {
    lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
    if (*(int *)(lVar5 + 0x100) != 0) {
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      GetTitleString(*(uint *)(lVar5 + 0x100),(string *)&local_48);
    }
    if (((this[0x256] == (DlgAchievement)0x1) && (*(long *)(this + 0x698) != 0)) &&
       (iVar2 = *(int *)(*(long *)(this + 0x698) + 0x168), iVar2 != 0)) {
      lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      iVar3 = *(int *)(lVar5 + 0x100);
      (**(code **)(**(long **)(this + 0x4c0) + 0x2a0))(*(long **)(this + 0x4c0),iVar2 != iVar3);
      if (this[0x9a8] != (DlgAchievement)(iVar2 == iVar3)) {
        this[0x9a8] = (DlgAchievement)(iVar2 == iVar3);
      }
    }
  }
  pppuVar1 = (undefined8 ***)local_48;
  if (-1 < local_38) {
    pppuVar1 = &local_48;
  }
  BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x60),*(undefined8 *)(this + 0xa40),pppuVar1,0,0,0);
  if (local_38 < 0) {
    operator_delete(local_48);
  }
  return;
}
