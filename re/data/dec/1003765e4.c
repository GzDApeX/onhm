// ==== onPressed @ 1003765e4 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CPageAuction::onPressed(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuction::onPressed
          (CPageAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  long lVar4;
  undefined8 uVar5;
  ulong uVar6;
  CPageAuction *pCVar7;
  long lVar8;
  long *plVar9;
  
  iVar2 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  if ((iVar2 == 0) || (*(int *)(*(long *)(this + 0x3c0) + 0x264) == 0)) {
    ScrollCycle::onPressed(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
  }
  if (*(character **)(this + 0x350) == param_2) {
    pCVar7 = this + 0x378;
    if ((char)this[0x38f] < '\0') {
      pCVar7 = *(CPageAuction **)pCVar7;
    }
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x370),*(undefined8 *)(this + 0x3a0),pCVar7,ram0x000100ff068c,0
               ,0);
  }
  if (*(character **)(this + 0x2e8) == param_2) {
    pCVar7 = this + 0x310;
    if ((char)this[0x327] < '\0') {
      pCVar7 = *(CPageAuction **)pCVar7;
    }
    BaseMenu::SetSWFText
              (*(BaseMenu **)(this + 0x308),*(undefined8 *)(this + 0x338),pCVar7,ram0x000100ff068c,0
               ,0);
  }
  iVar2 = BaseBag::onBagPressed
                    (*(char **)(this + 0x3c0),(character *)param_1,(int)param_2,
                     (Cursor *)(ulong)(uint)param_3);
  if (-1 < iVar2) {
    lVar8 = *(long *)(this + 0x3c0);
    lVar4 = bag_ItemData::GetItem((bag_ItemData *)(lVar8 + 800));
    if (((lVar4 != 0) &&
        (lVar4 = bag_ItemData::GetItem((bag_ItemData *)(lVar8 + 800)),
        1 < *(uint *)(*(long *)(lVar4 + 0x18) + 0xc))) && (*(int *)(this + 0x884) == 0)) {
      *(undefined4 *)(this + 0x884) = 1;
      uVar3 = System::GetAppTime();
      *(undefined4 *)(this + 0x880) = uVar3;
      uVar5 = *(undefined8 *)param_4;
      *(undefined8 *)(this + 0x898) = *(undefined8 *)(param_4 + 8);
      *(undefined8 *)(this + 0x890) = uVar5;
      uVar5 = bag_ItemData::GetItem((bag_ItemData *)(lVar8 + 800));
      *(undefined8 *)(this + 0x888) = uVar5;
    }
  }
  if (*(int *)(this + 0x884) == 3) {
    plVar9 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x438);
    iVar2 = (**(code **)(*plVar9 + 0xa0))(plVar9);
    if (iVar2 != 0) {
      (**(code **)(*plVar9 + 0x88))(plVar9,0,1);
    }
    *(undefined4 *)(this + 0x884) = 0;
    *(undefined8 *)(this + 0x888) = 0;
  }
  iVar2 = (**(code **)(*(long *)**(undefined8 **)(this + 0x838) + 0x38))
                    ((long *)**(undefined8 **)(this + 0x838),param_2);
  if (iVar2 == 0) {
    uVar6 = (**(code **)(**(long **)(*(long *)(this + 0x838) + 8) + 0x38))
                      (*(long **)(*(long *)(this + 0x838) + 8),param_2);
    if ((uVar6 & 1) == 0) {
      uVar6 = (**(code **)(**(long **)(*(long *)(this + 0x838) + 0x10) + 0x38))
                        (*(long **)(*(long *)(this + 0x838) + 0x10),param_2);
      if ((uVar6 & 1) == 0) goto LAB_100376818;
      lVar4 = 2;
    }
    else {
      lVar4 = 1;
    }
  }
  else {
    lVar4 = 0;
  }
  uVar1 = *(uint *)(this + 0x870);
  if ((uVar1 < 3) && (uVar1 != (uint)lVar4)) {
    plVar9 = *(long **)(*(long *)(this + 0x838) + (ulong)uVar1 * 8);
    (**(code **)(*plVar9 + 0x30))(plVar9,0);
  }
  plVar9 = *(long **)(*(long *)(this + 0x838) + lVar4 * 8);
  (**(code **)(*plVar9 + 0x30))(plVar9,1);
LAB_100376818:
  *(undefined8 *)(this + 0x3b8) = *(undefined8 *)param_4;
  DlgBase::onPressed((DlgBase *)this,param_1,param_2,param_3,param_4);
  return;
}
