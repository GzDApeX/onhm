// ==== Show @ 1002ac4a4 ====

/* DlgSelRanDungeonProf::Show(bool, bool) */

void __thiscall DlgSelRanDungeonProf::Show(DlgSelRanDungeonProf *this,bool param_1,bool param_2)

{
  int iVar1;
  ulong uVar2;
  long lVar3;
  long *plVar4;
  DlgSelRanDungeonProf *pDVar5;
  undefined8 uVar6;
  
  uVar2 = (**(code **)(*(long *)this + 0xa0))();
  if (!param_1) {
    if ((uVar2 & 1) == 0) {
      return;
    }
    goto LAB_1002ac644;
  }
  if ((uVar2 & 1) != 0) {
    return;
  }
  if (DAT_100fd7a30 == 1) {
    *(undefined1 *)(*(long *)(this + 0x268) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x270) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x278) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x280) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
    plVar4 = *(long **)(this + 0x2b0);
    *(undefined1 *)((long)plVar4 + 0x103) = 1;
    (**(code **)(*plVar4 + 0x2a0))(plVar4,DAT_100fd7a50);
    uVar6 = 0;
  }
  else {
    if (DAT_100fd7a30 != 3) goto LAB_1002ac644;
    *(undefined1 *)(*(long *)(this + 0x268) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x270) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x278) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x280) + 0x103) = 1;
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
    *(undefined4 *)(this + 0x2d0) = 0;
    lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    iVar1 = *(int *)(*(long *)(lVar3 + 0x18) + 0x84);
    uVar6 = 2;
    (**(code **)(**(long **)(this + 0x268) + 0x2a0))(*(long **)(this + 0x268),2);
    (**(code **)(**(long **)(this + 0x270) + 0x2a0))(*(long **)(this + 0x270),2);
    (**(code **)(**(long **)(this + 0x278) + 0x2a0))(*(long **)(this + 0x278),0);
    if (iVar1 == 1) {
      pDVar5 = this + 0x268;
    }
    else {
      if (iVar1 != 4) goto LAB_1002ac620;
      pDVar5 = this + 0x270;
    }
    (**(code **)(**(long **)pDVar5 + 0x2a0))(*(long **)pDVar5,0);
  }
LAB_1002ac620:
  (**(code **)(**(long **)(this + 0x2a0) + 0x2a0))(*(long **)(this + 0x2a0),uVar6);
  (**(code **)(*(long *)this + 0xd0))(this);
LAB_1002ac644:
  DlgBase::Show((DlgBase *)this,param_1,param_2);
  return;
}
