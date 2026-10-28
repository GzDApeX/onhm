// ==== Show @ 100316ab4 ====

/* DlgTrade::Show(bool, bool) */

void __thiscall DlgTrade::Show(DlgTrade *this,bool param_1,bool param_2)

{
  long *plVar1;
  undefined *puVar2;
  int iVar3;
  DlgTrade *pDVar4;
  long *plVar5;
  long lVar6;
  long lVar7;
  DlgBase *pDVar8;
  float local_48;
  undefined4 uStack_44;
  
  puVar2 = PTR_s_instance_100f7db78;
  if (param_1) {
    iVar3 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x530) + 0xa0))();
    lVar6 = *(long *)puVar2;
    if (iVar3 != 0) {
      (**(code **)(**(long **)(lVar6 + 0x530) + 0x88))(*(long **)(lVar6 + 0x530),0,1);
      lVar6 = *(long *)puVar2;
    }
    DlgBase::RegisterRejection((DlgBase *)this,*(undefined8 *)(lVar6 + 0x4b8),0);
    pDVar4 = (DlgTrade *)0x0;
    if (*(long *)(*(long *)puVar2 + 0x308) != 0) {
      pDVar4 = (DlgTrade *)MCToolBar::CloseAllChild();
    }
    if ((*(byte *)(*(long *)(this + 8) + 0x103) & 1) == 0) {
      _ChangeViewStatus(pDVar4,true);
      pDVar8 = *(DlgBase **)(*(long *)puVar2 + 0x2e8);
      if (pDVar8 != (DlgBase *)0x0) {
        DlgBase::ShowNotEffect(pDVar8,true);
        pDVar8[0x298] = (DlgBase)0x1;
        uStack_44 = *(undefined4 *)(this + 0x6c);
        local_48 = *(float *)(this + 0x68) + *(float *)(this + 0x78) + -6.0;
        DlgBase::SetDlgPos(pDVar8,(position2d *)&local_48);
        if (*(long *)(pDVar8 + 0x2a8) != 0) {
          *(undefined1 *)(*(long *)(pDVar8 + 0x2a8) + 0x103) = 0;
        }
        DlgItem::ShowHeadbg((DlgItem *)pDVar8,true);
        *(DlgBase **)(this + 1000) = pDVar8;
      }
      UpdateItem(this);
      (**(code **)(*(long *)this + 0x140))(this);
    }
  }
  else {
    *(undefined8 *)(this + 1000) = 0;
    puVar2 = PTR_s_instance_100f7db78;
    if (*(char *)(*(long *)(this + 8) + 0x103) == '\x01') {
      lVar6 = *(long *)PTR_s_instance_100f7db78;
      pDVar8 = *(DlgBase **)(lVar6 + 0x2e8);
      if (pDVar8 != (DlgBase *)0x0) {
        if (*(long *)(pDVar8 + 0x2a8) != 0) {
          *(undefined1 *)(*(long *)(pDVar8 + 0x2a8) + 0x103) = 1;
        }
        DlgBase::ShowNotEffect(pDVar8,false);
        DlgItem::ShowHeadbg((DlgItem *)pDVar8,false);
        lVar6 = *(long *)puVar2;
      }
      lVar7 = *(long *)(lVar6 + 0x398);
      plVar5 = (long *)(lVar7 + 600);
      do {
        plVar5 = (long *)plVar5[1];
        if (plVar5 == (long *)(lVar7 + 600)) goto LAB_100316c78;
      } while ((DlgTrade *)plVar5[2] != this + 600);
      lVar6 = *plVar5;
      plVar1 = (long *)plVar5[1];
      *(long **)(lVar6 + 8) = plVar1;
      *plVar1 = lVar6;
      *(long *)(lVar7 + 0x268) = *(long *)(lVar7 + 0x268) + -1;
      operator_delete(plVar5);
      DlgGoodsDesc::_Close(SUB81(*(undefined8 *)(*(long *)puVar2 + 0x398),0));
      lVar6 = *(long *)puVar2;
LAB_100316c78:
      plVar5 = *(long **)(lVar6 + 0x430);
      if ((plVar5 != (long *)0x0) && (iVar3 = (**(code **)(*plVar5 + 0xa0))(plVar5), iVar3 != 0)) {
        (**(code **)(*plVar5 + 0x88))(plVar5,0,0);
      }
      (**(code **)(*(long *)this + 0x170))(this,0);
    }
  }
  pDVar4 = (DlgTrade *)DlgBase::Show((DlgBase *)this,param_1,param_2);
  *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x2f0) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x2f8) + 0x103) = 1;
  *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x308) + 0x103) = 0;
  this[0x330] = (DlgTrade)0x1;
  if (!param_1) {
    _ChangeViewStatus(pDVar4,false);
  }
  return;
}
