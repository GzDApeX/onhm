// ==== onButtonReleasedOutside @ 100377038 ====

/* CPageAuction::onButtonReleasedOutside(char*, gameswf::character const*, int, RenderFX::Cursor
   const&) */

void __thiscall
CPageAuction::onButtonReleasedOutside
          (CPageAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  CGameSession *this_00;
  ulong uVar2;
  long *plVar3;
  int iVar4;
  CPageAuction *pCVar5;
  long lVar6;
  float fVar7;
  float fVar8;
  int local_70;
  Item *local_68;
  void *local_60;
  int local_58;
  
  iVar1 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  if ((iVar1 == 0) || (*(int *)(*(long *)(this + 0x3c0) + 0x264) == 0)) {
    ScrollCycle::onReleased
              (*(char **)(this + 0x228),(character *)param_1,(int)param_2,
               (Cursor *)(ulong)(uint)param_3);
  }
  if (*(character **)(this + 0x350) == param_2) {
    pCVar5 = this + 0x378;
    if ((char)this[0x38f] < '\0') {
      pCVar5 = *(CPageAuction **)pCVar5;
    }
    BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x370),*(undefined8 *)(this + 0x3a0),pCVar5,0,0,0);
  }
  if (*(character **)(this + 0x2e8) == param_2) {
    pCVar5 = this + 0x310;
    if ((char)this[0x327] < '\0') {
      pCVar5 = *(CPageAuction **)pCVar5;
    }
    BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x308),*(undefined8 *)(this + 0x338),pCVar5,0,0,0);
  }
  if (*(int *)(this + 0x884) - 2U < 2) {
    BaseBag::onBagReleased(*(BaseBag **)(this + 0x3c0),param_1,param_2,param_3,param_4);
    return;
  }
  if (*(int *)(this + 0x884) == 1) {
    *(undefined4 *)(this + 0x884) = 0;
  }
  BaseBag::onBagReleased(*(BaseBag **)(this + 0x3c0),param_1,param_2,param_3,param_4);
  if (local_70 == 2) {
    uVar2 = IsBagItemIconGray(local_60);
    if ((uVar2 & 1) == 0) {
      plVar3 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 800);
      if ((plVar3 == (long *)0x0) || (iVar1 = (**(code **)(*plVar3 + 0xa0))(plVar3), iVar1 == 0)) {
        this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
        iVar4 = *(int *)(local_68 + 0x20);
        iVar1 = *(int *)((long)local_60 + 0x20);
      }
      else {
        iVar4 = *(int *)(local_68 + 0x20);
        if (((int)plVar3[0x74] == iVar4) ||
           (iVar1 = *(int *)((long)local_60 + 0x20), (int)plVar3[0x74] == iVar1))
        goto LAB_100377210;
        this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
      }
LAB_10037720c:
      CGameSession::SendSwapItem(this_00,iVar4,iVar1);
    }
  }
  else if (local_70 == 1) {
    this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
    iVar4 = *(int *)(local_68 + 0x20);
    iVar1 = local_58 + 0x15;
    goto LAB_10037720c;
  }
LAB_100377210:
  uVar2 = (**(code **)(*(long *)**(undefined8 **)(this + 0x838) + 0x38))
                    ((long *)**(undefined8 **)(this + 0x838),param_2);
  if ((uVar2 & 1) == 0) {
    uVar2 = (**(code **)(**(long **)(*(long *)(this + 0x838) + 8) + 0x38))
                      (*(long **)(*(long *)(this + 0x838) + 8),param_2);
    if ((uVar2 & 1) == 0) {
      iVar1 = (**(code **)(**(long **)(*(long *)(this + 0x838) + 0x10) + 0x38))
                        (*(long **)(*(long *)(this + 0x838) + 0x10),param_2);
      if (iVar1 == 0) goto LAB_100377290;
      lVar6 = 2;
    }
    else {
      lVar6 = 1;
    }
  }
  else {
    lVar6 = 0;
  }
  plVar3 = *(long **)(*(long *)(this + 0x838) + lVar6 * 8);
  (**(code **)(*plVar3 + 0x30))(plVar3,0);
LAB_100377290:
  fVar8 = *(float *)(this + 0x3b8);
  fVar7 = *(float *)(this + 0x3bc);
  iVar1 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  if ((((iVar1 != 0) && (*(int *)(this + 0x478) <= (int)fVar8)) &&
      (*(int *)(this + 0x47c) <= (int)fVar7)) &&
     ((((int)fVar8 <= *(int *)(this + 0x480) && ((int)fVar7 <= *(int *)(this + 0x484))) &&
      (local_68 != (Item *)0x0)))) {
    SetAuction(this,local_68);
    *(undefined1 *)(*(long *)(this + 0x428) + 0x103) = 0;
  }
  DlgBase::onButtonReleasedOutside
            ((char *)this,(character *)param_1,(int)param_2,(Cursor *)(ulong)(uint)param_3);
  return;
}
