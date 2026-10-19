// ==== onClicked @ 1001df74c ====

/* DlgBusinessSkills::onClicked(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
DlgBusinessSkills::onClicked
          (DlgBusinessSkills *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  long lVar1;
  long lVar2;
  ulong uVar3;
  long lVar4;
  uint uVar5;
  ulong uVar6;
  int iVar7;
  uint uVar8;
  long *plVar9;
  int iVar10;
  ulong uVar11;
  ProductsGroup *this_00;
  DlgBase *pDVar12;
  float fVar13;
  float fVar14;
  
  if (*(character **)(this + 0x280) != param_2) {
    ProductsGroup::onClicked(*(ProductsGroup **)(this + 0x2c0),param_1,param_2,param_3,param_4);
    goto LAB_1001df970;
  }
  if ((*(byte *)(*(long *)(this + 0x288) + 0x103) & 1) != 0) {
    pDVar12 = *(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x3a8);
    DlgBase::ClearControllerItems(pDVar12);
    (**(code **)(*(long *)pDVar12 + 0x140))(pDVar12);
    lVar2 = *(long *)(pDVar12 + 0x1c0) - *(long *)(pDVar12 + 0x1b8);
    if (lVar2 != 0) {
      lVar4 = 0;
      do {
        if (*(long *)(this + 0x280) == *(long *)(*(long *)(pDVar12 + 0x1b8) + lVar4 * 8)) {
          *(int *)(pDVar12 + 0x120) = (int)lVar4;
          break;
        }
        lVar4 = lVar4 + 1;
      } while (lVar2 >> 3 != lVar4);
    }
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
    goto LAB_1001df970;
  }
  SfxUI::Play2DSfx(5,0,0);
  *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
  lVar2 = *(long *)(this + 0x2a0);
  if (*(long *)(this + 0x2a8) - lVar2 != 0) {
    uVar3 = (*(long *)(this + 0x2a8) - lVar2 >> 4) * -0x5555555555555555;
    iVar7 = *(int *)(this + 0x2b8);
    if ((uVar3 < 2) || ((int)(uVar3 - 1) == -1 || uVar3 - 1 >> 0x20 != 0)) {
      uVar6 = 0;
      uVar8 = 0;
    }
    else {
      uVar6 = uVar3 & 0x1fffffffe;
      uVar8 = (uint)uVar6;
      plVar9 = (long *)(lVar2 + 0x38);
      uVar11 = uVar6;
      iVar10 = iVar7;
      do {
        lVar4 = *plVar9;
        *(bool *)(plVar9[-6] + 0x103) = iVar10 == 0;
        *(bool *)(lVar4 + 0x103) = iVar10 == 1;
        iVar10 = iVar10 + -2;
        uVar11 = uVar11 - 2;
        plVar9 = plVar9 + 0xc;
      } while (uVar11 != 0);
      if (uVar3 - uVar6 == 0) goto LAB_1001df888;
    }
    iVar7 = iVar7 - uVar8;
    do {
      uVar8 = uVar8 + 1;
      *(bool *)(*(long *)(lVar2 + uVar6 * 0x30 + 8) + 0x103) = iVar7 == 0;
      uVar6 = (ulong)uVar8;
      iVar7 = iVar7 + -1;
    } while (uVar6 <= uVar3 && uVar3 - uVar6 != 0);
  }
LAB_1001df888:
  pDVar12 = *(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x3a8);
  DlgBase::ClearControllerItems(pDVar12);
  *(undefined4 *)(pDVar12 + 0x120) = 0;
  DlgBase::PushControllerItem(pDVar12,*(character **)(this + 0x280),false,1);
  DlgBase::PushControllerItem(pDVar12,(character *)**(undefined8 **)(this + 0x2a0),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0x30),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0x60),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0x90),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0xc0),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0xf0),false,1);
  DlgBase::PushControllerItem(pDVar12,*(character **)(*(long *)(this + 0x2a0) + 0x120),false,1);
LAB_1001df970:
  lVar2 = *(long *)(this + 0x288);
  if ((*(char *)(lVar2 + 0x103) == '\x01') && (*(character **)(this + 0x280) != param_2)) {
    uVar8 = *(uint *)(this + 0x2b8);
    lVar4 = *(long *)(this + 0x2a0);
    *(undefined1 *)(*(long *)(lVar4 + (ulong)uVar8 * 0x30 + 8) + 0x103) = 0;
    if ((*(float *)(this + 0x2e0) < *(float *)param_4) &&
       (*(float *)param_4 < *(float *)(this + 0x2e0) + *(float *)(this + 0x2ec))) {
      fVar14 = *(float *)(this + 0x2f0);
      fVar13 = fVar14 + (*(float *)(param_4 + 4) - *(float *)(this + 0x2e4));
      if (*(float *)(param_4 + 4) + fVar14 <= *(float *)(this + 0x2e4)) {
        fVar13 = 0.0;
      }
      uVar5 = (uint)(fVar13 / fVar14);
      uVar3 = (ulong)uVar8;
      if ((int)uVar5 < 7) {
        *(uint *)(this + 0x2b8) = uVar5;
        *(undefined1 *)(*(long *)(lVar4 + (ulong)uVar5 * 0x30 + 8) + 0x103) = 1;
        uVar3 = (ulong)uVar5;
      }
      *(undefined1 *)(lVar2 + 0x103) = 0;
      _setDropTypeText(this,uVar3);
      iVar7 = *(int *)(this + 0x2b8);
      lVar2 = *(long *)(this + 0x2d0);
      iVar10 = *(int *)(lVar2 + 0xc);
      *(int *)(lVar2 + 0xc) = iVar7;
      *(undefined4 *)(lVar2 + 0x10) = 0xffffffff;
      if (iVar7 == iVar10) {
        ProductsGroup::resetDisplay(*(ProductsGroup **)(this + 0x2c0));
        return;
      }
      SfxUI::Play2DSfx(8,0,0);
      this_00 = *(ProductsGroup **)(this + 0x2c0);
      ProductsGroup::resetDisplay(this_00);
      *(undefined4 *)(this_00 + 0x150) = 0;
      ProductsGroup::_resetScroll
                (this_00,(ScrollParameters *)(this_00 + 0x130),(vector *)(this_00 + 0x100));
      lVar4 = *(long *)PTR_s_instance_100f7db40;
      lVar2 = 0x30;
      if (*(char *)(lVar4 + 8) == '\0') {
        lVar2 = 0x60;
      }
      uVar8 = *(uint *)(lVar4 + 0xc);
      if (uVar8 == 0) {
        lVar2 = 0x18;
        if (*(char *)(lVar4 + 8) == '\0') {
          lVar2 = 0x48;
        }
        iVar7 = (int)((ulong)(((long *)(lVar4 + lVar2))[1] - *(long *)(lVar4 + lVar2)) >> 3);
      }
      else if (((int)uVar8 < 1) ||
              (lVar1 = *(long *)(lVar4 + lVar2),
              (int)((ulong)(((long *)(lVar4 + lVar2))[1] - lVar1) >> 3) < (int)uVar8)) {
        iVar7 = 0;
      }
      else {
        iVar7 = *(int *)(lVar1 + (ulong)uVar8 * 8 + -4);
      }
      ScrollFreeFade::SetVisible(*(ScrollFreeFade **)(this_00 + 0xe8),6 < iVar7);
      return;
    }
  }
  return;
}
