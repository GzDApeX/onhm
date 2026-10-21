// ==== _ResetItemSlotShow @ 100331b10 ====

/* CGemEmbed::_ResetItemSlotShow() */

void __thiscall CGemEmbed::_ResetItemSlotShow(CGemEmbed *this)

{
  uint uVar1;
  ItemPrototype IVar2;
  int iVar3;
  long lVar4;
  CTableCache *pCVar5;
  ItemPrototype *this_00;
  long *plVar6;
  Item *this_01;
  void *pvVar7;
  undefined4 uVar8;
  uint *puVar9;
  CGemEmbed *pCVar10;
  CGemEmbed *pCVar11;
  
  lVar4 = _GetItemInBag(this,*(int *)(this + 0x1c0));
  if (lVar4 == 0) {
    _Reset(this);
    return;
  }
  pCVar5 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  this_00 = operator_new(0x270);
  ItemPrototype::ItemPrototype(this_00);
  puVar9 = (uint *)(lVar4 + 0xac);
  pCVar10 = this + 0x1c8;
  pCVar11 = this + 0xe8;
  lVar4 = 3;
  do {
    plVar6 = *(long **)(pCVar11 + -0x18);
    if (plVar6 != (long *)0x0) {
      if (puVar9[3] - 1 < 3) {
        uVar8 = *(undefined4 *)(&DAT_100d14500 + (ulong)(puVar9[3] - 1) * 4);
      }
      else {
        uVar8 = 3;
      }
      (**(code **)(*plVar6 + 0x2a0))(plVar6,uVar8);
    }
    if (*(long *)(pCVar11 + -0x10) != 0) {
      *(undefined1 *)(*(long *)(pCVar11 + -0x10) + 0x103) = 0;
    }
    uVar1 = *puVar9;
    if (*(long *)(pCVar11 + -8) != 0) {
      *(bool *)(*(long *)(pCVar11 + -8) + 0x103) = uVar1 == 1;
    }
    plVar6 = *(long **)pCVar11;
    if (plVar6 != (long *)0x0) {
      (**(code **)(*plVar6 + 0x2a0))(plVar6,uVar1 == 1);
    }
    if (*(long *)pCVar10 == 0) {
      if (1 < uVar1) goto LAB_100331c30;
    }
    else if ((1 < uVar1) && (*(uint *)(*(long *)pCVar10 + 0x24) != uVar1)) {
LAB_100331c30:
      iVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar1,this_00);
      if (iVar3 != 0) {
        this_01 = operator_new(0x100);
        Item::Item(this_01);
        Item::LoadFromItemProto(this_01,this_00);
        if (*(long **)pCVar10 != (long *)0x0) {
          (**(code **)(**(long **)pCVar10 + 8))();
          *(undefined8 *)pCVar10 = 0;
        }
        *(Item **)pCVar10 = this_01;
      }
    }
    pCVar11 = pCVar11 + 0x40;
    puVar9 = puVar9 + 1;
    pCVar10 = pCVar10 + 8;
    lVar4 = lVar4 + -1;
    if (lVar4 == 0) {
      pvVar7 = *(void **)(this_00 + 0x230);
      if (pvVar7 != (void *)0x0) {
        *(void **)(this_00 + 0x238) = pvVar7;
        operator_delete(pvVar7);
      }
      if ((char)this_00[0x22f] < '\0') {
        operator_delete(*(void **)(this_00 + 0x218));
        IVar2 = this_00[0x207];
      }
      else {
        IVar2 = this_00[0x207];
      }
      if ((char)IVar2 < '\0') {
        operator_delete(*(void **)(this_00 + 0x1f0));
        IVar2 = this_00[0x1c7];
      }
      else {
        IVar2 = this_00[0x1c7];
      }
      if ((char)IVar2 < '\0') {
        operator_delete(*(void **)(this_00 + 0x1b0));
        IVar2 = this_00[0x19f];
      }
      else {
        IVar2 = this_00[0x19f];
      }
      if ((char)IVar2 < '\0') {
        operator_delete(*(void **)(this_00 + 0x188));
      }
      operator_delete(this_00);
      *(undefined8 *)(this + 0x1e0) = 0xffffffffffffffff;
      return;
    }
  } while( true );
}
