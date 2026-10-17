// refs to 0x100121020:
//   from Entry Point  (no fn)
//   from 10118d499  (no fn)
//   from 100223d2c  in _AdjustDialog @ 100223a10
//   from 1002433b8  in ShowItemInfo @ 100242aa0
//   from 100244bc8  in _AdjustDialog @ 100244a4c
//   from 100244218  in SetItemInfoAndShow @ 100243e94
//   from 10024a384  in GetItemList @ 10024a2ac
//   from 100216a40  in Show @ 1002169d4
//   from 100222ddc  in _AdjustControlPad @ 100222abc
//   from 10022312c  in _AdjustControlPad @ 100222abc
//   from 1002231f4  in _AdjustControlPad @ 100222abc
//   from 10022326c  in _AdjustControlPad @ 100222abc
//   from 100224324  in Update @ 10022414c
//   from 100243838  in Update @ 100243708
// refs to 0x100121018:
//   from Entry Point  (no fn)
//   from 10118d498  (no fn)

// ==== _AdjustDialog @ 100223a10 ====

/* DlgGoodsDesc::_AdjustDialog() */

void __thiscall DlgGoodsDesc::_AdjustDialog(DlgGoodsDesc *this)

{
  float *pfVar1;
  undefined8 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  float fVar7;
  int iVar8;
  long lVar9;
  int iVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  long *plVar13;
  ItemStorage *this_00;
  int iVar14;
  int iVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  double dVar20;
  int local_cc;
  int local_c8 [2];
  int local_c0;
  undefined8 *local_b8;
  uint local_b0;
  undefined2 local_a8 [12];
  
  local_a8[0] = 0;
  gameswf::as_value::set_double((as_value *)local_a8,(double)*(float *)(this + 0x78));
  plVar13 = *(long **)(this + 8);
  local_c8[0] = CONCAT22(local_c8[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_c8,6);
  puVar2 = local_b8;
  if (local_c8[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined8 *)((ulong)local_c8 | 1);
  }
  *(undefined4 *)((long)puVar2 + 3) = 0x687464;
  *(undefined4 *)puVar2 = 0x6469775f;
  local_b0 = local_b0 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar13 + 0x38))(plVar13,local_c8,local_a8);
  if (local_c8[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_b8,(long)local_c0);
  }
  gameswf::as_value::set_double((as_value *)local_a8,(double)*(float *)(this + 0x7c));
  plVar13 = *(long **)(this + 8);
  local_c8[0] = CONCAT22(local_c8[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_c8,7);
  puVar2 = local_b8;
  if (local_c8[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined8 *)((ulong)local_c8 | 1);
  }
  *puVar2 = 0x7468676965685f;
  local_b0 = local_b0 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar13 + 0x38))(plVar13,local_c8,local_a8);
  if (local_c8[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_b8,(long)local_c0);
  }
  fVar7 = _scaling_Y;
  fVar19 = _scaling_X;
  iVar8 = _SCREEN_HEIGHT;
  iVar10 = _SCREEN_WIDTH;
  fVar16 = (float)(**(code **)(**(long **)(this + 8) + 0x250))();
  iVar14 = 0;
  iVar15 = *(int *)(this + 0x5e8);
  if (iVar15 < 4) {
    if (iVar15 == 0) {
      fVar17 = (float)(**(code **)(**(long **)(this + 0x288) + 0x250))();
      goto LAB_100223c7c;
    }
    if (iVar15 == 2) {
      fVar17 = (float)(**(code **)(**(long **)(this + 0x288) + 0x250))();
      fVar18 = (float)(**(code **)(**(long **)(this + 0x410) + 0x250))();
      goto LAB_100223c44;
    }
  }
  else if ((iVar15 - 4U < 4) || (iVar15 == 9)) {
    if (((*(byte *)(*(long *)(this + 0x4a0) + 0x103) & 1) == 0) &&
       (*(char *)(*(long *)(this + 0x4b8) + 0x103) != '\x01')) {
      fVar17 = (float)(**(code **)(**(long **)(this + 0x288) + 0x250))();
    }
    else {
      fVar17 = (float)(**(code **)(**(long **)(this + 0x288) + 0x250))();
      fVar18 = (float)(**(code **)(**(long **)(this + 0x498) + 0x250))();
LAB_100223c44:
      fVar17 = fVar17 - fVar18;
    }
LAB_100223c7c:
    iVar14 = (int)(fVar17 / 20.0 + 0.5);
  }
  iVar15 = (int)((float)iVar10 / (fVar19 * 3.0));
  if (((*(char *)(*(long *)(this + 0x288) + 0x103) == '\x01') &&
      ((*(byte *)(*(long *)(this + 0x2a0) + 0x103) & 1) != 0)) ||
     ((*(char *)(*(long *)(this + 0x498) + 0x103) == '\x01' &&
      (*(char *)(*(long *)(this + 0x4a0) + 0x103) == '\x01')))) {
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    this_00 = *(ItemStorage **)(lVar9 + 0x8900);
    if (this_00 != (ItemStorage *)0x0) {
      local_cc = -1;
      local_c8[0] = -1;
      lVar9 = Item::GetProto((Item *)(this + 0x4e8));
      if (lVar9 != 0) {
        lVar9 = Item::GetProto((Item *)(this + 0x4e8));
        ItemStorage::GetEquipSlotByType(this_00,*(uint *)(lVar9 + 0x2c),local_c8,&local_cc);
      }
      if ((local_c8[0] != -1) && (local_cc != -1)) {
        fVar19 = (float)_SCREEN_WIDTH;
        if (*(int *)(this + 0x610) < (int)(fVar19 / (_scaling_X * 4.0))) {
          iVar10 = -10;
        }
        else if ((int)((float)(_SCREEN_WIDTH * 3) / (_scaling_X * 4.0)) < *(int *)(this + 0x610)) {
          iVar10 = (int)(fVar19 / _scaling_X) - iVar15;
        }
        else {
          iVar10 = ((int)(fVar19 / (_scaling_X + _scaling_X)) - iVar15 / 2) + -10;
        }
        *(int *)(this + 0x610) = iVar10;
      }
    }
  }
  iVar6 = _SCREEN_HEIGHT;
  iVar5 = (int)(fVar16 / 20.0 + 0.5) - iVar14;
  iVar3 = *(int *)(this + 0x610);
  iVar4 = ((int)((float)_SCREEN_WIDTH / _scaling_X + 0.5) - iVar3) + -0x19;
  iVar10 = (iVar3 - iVar15) + -0x19;
  if (iVar15 <= iVar4) {
    iVar10 = iVar3 + 0x19;
  }
  iVar3 = *(int *)(this + 0x614);
  if ((float)iVar3 <= (float)iVar8 / (fVar7 + fVar7)) {
    iVar8 = _IsDevice_iPad();
    pfVar1 = &_scaling_X;
    if (iVar8 == 0) {
      pfVar1 = &_scaling_Y;
    }
    iVar3 = (int)((float)iVar6 / *pfVar1 + 0.5) - iVar5;
    iVar8 = *(int *)(this + 0x614);
    if (iVar3 <= *(int *)(this + 0x614)) {
      iVar8 = iVar3;
    }
    uVar11 = 3;
    uVar12 = 1;
  }
  else {
    uVar11 = 4;
    uVar12 = 2;
    iVar8 = iVar3 - iVar5;
    if (iVar8 == 0 || iVar3 < iVar5) {
      uVar11 = 4;
      if (iVar15 <= iVar4) {
        uVar11 = 2;
      }
      dVar20 = 25.0;
      goto LAB_100223ed8;
    }
  }
  iVar3 = _SCREEN_HEIGHT;
  if (iVar15 <= iVar4) {
    uVar11 = uVar12;
  }
  dVar20 = 25.0;
  if (0x18 < iVar8) {
    iVar15 = _IsDevice_iPad();
    pfVar1 = &_scaling_X;
    if (iVar15 == 0) {
      pfVar1 = &_scaling_Y;
    }
    fVar19 = (float)iVar3 / *pfVar1 - (float)iVar5;
    if ((float)iVar5 + (float)iVar8 <= (float)iVar3 / *pfVar1) {
      fVar19 = (float)iVar8;
    }
    dVar20 = (double)fVar19;
  }
LAB_100223ed8:
  gameswf::as_value::set_double((as_value *)local_a8,(double)iVar10);
  plVar13 = *(long **)(this + 8);
  local_c8[0] = CONCAT22(local_c8[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_c8,2);
  puVar2 = local_b8;
  if (local_c8[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined8 *)((ulong)local_c8 | 1);
  }
  *(undefined1 *)((long)puVar2 + 2) = 0;
  *(undefined2 *)puVar2 = 0x785f;
  local_b0 = local_b0 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar13 + 0x38))(plVar13,local_c8,local_a8);
  if (local_c8[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_b8,(long)local_c0);
  }
  gameswf::as_value::set_double((as_value *)local_a8,dVar20);
  plVar13 = *(long **)(this + 8);
  local_c8[0] = CONCAT22(local_c8[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_c8,2);
  puVar2 = local_b8;
  if (local_c8[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined8 *)((ulong)local_c8 | 1);
  }
  *(undefined1 *)((long)puVar2 + 2) = 0;
  *(undefined2 *)puVar2 = 0x795f;
  local_b0 = local_b0 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar13 + 0x38))(plVar13,local_c8,local_a8);
  if (local_c8[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_b8,(long)local_c0);
  }
  plVar13 = *(long **)(this + 0x20);
  if (plVar13 != (long *)0x0) {
    (**(code **)(*plVar13 + 0x38))(plVar13,uVar11,0);
    (**(code **)(**(long **)(this + 0x20) + 0x48))(*(long **)(this + 0x20),0x19,iVar14 + 0xf);
    (**(code **)(**(long **)(this + 0x20) + 0x18))();
  }
  gameswf::as_value::drop_refs((as_value *)local_a8);
  return;
}



// ==== ShowItemInfo @ 100242aa0 ====

/* DlgItemInfo::ShowItemInfo(ItemPrototype&) */

void __thiscall DlgItemInfo::ShowItemInfo(DlgItemInfo *this,ItemPrototype *param_1)

{
  char *pcVar1;
  uint uVar2;
  undefined *puVar3;
  bool bVar4;
  undefined4 uVar5;
  int iVar6;
  undefined8 uVar7;
  DlgItemInfo *pDVar8;
  long lVar9;
  undefined8 uVar10;
  long *plVar11;
  long *plVar12;
  long lVar13;
  long lVar14;
  float fVar15;
  double dVar16;
  double dVar17;
  double dVar18;
  uint local_c0 [2];
  int local_b8;
  char *local_b0;
  uint local_a8;
  uint local_a0 [7];
  float local_84;
  
  (**(code **)(*(long *)this + 0x88))(this,0,0);
  ItemProtoDisplayImpl::DisplayItemProto
            (*(ItemProtoDisplayImpl **)(this + 0x500),(Item *)(this + 0x380),param_1);
  fVar15 = (float)ItemProtoDisplayImpl::GetPropWinHeight(*(ItemProtoDisplayImpl **)(this + 0x500));
  puVar3 = PTR_s_instance_100f7db78;
  local_84 = fVar15;
  if (0.0 < fVar15) {
    local_a0[0] = local_a0[0] & 0xffff0000;
    plVar11 = *(long **)(this + 0x290);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar16 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    plVar11 = *(long **)(this + 0x298);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar17 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    gameswf::as_value::set_double((as_value *)local_a0,(double)(fVar15 + -14.0));
    plVar11 = *(long **)(this + 0x2c8);
    if (plVar11 != (long *)0x0) {
      local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
      gameswf::tu_string::resize((tu_string *)local_c0,2);
      pcVar1 = local_b0;
      if (local_c0[0]._0_1_ != (tu_string)0xff) {
        pcVar1 = (char *)((ulong)local_c0 | 1);
      }
      pcVar1[2] = '\0';
      pcVar1[0] = '_';
      pcVar1[1] = 'y';
      local_a8 = local_a8 & 0xfe000000 | 0xffffff;
      (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
      if (local_c0[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_b0,(long)local_b8);
      }
    }
    gameswf::as_value::set_double((as_value *)local_a0,(double)fVar15);
    plVar11 = *(long **)(this + 0x290);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    plVar11 = *(long **)(this + 0x2b0);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    gameswf::as_value::set_double
              ((as_value *)local_a0,(double)(fVar15 + ((float)dVar17 - (float)dVar16)));
    plVar11 = *(long **)(this + 0x298);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    gameswf::as_value::set_double((as_value *)local_a0,(double)(fVar15 + -1.5));
    plVar11 = *(long **)(this + 0x2b0);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    gameswf::as_value::set_double((as_value *)local_a0,(double)(fVar15 + -6.0));
    if ((*(long *)(*(long *)(*(long *)puVar3 + 800) + 8) == *(long *)(this + 8)) &&
       (plVar11 = *(long **)(this + 0x2d0), plVar11 != (long *)0x0)) {
      local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
      gameswf::tu_string::resize((tu_string *)local_c0,2);
      pcVar1 = local_b0;
      if (local_c0[0]._0_1_ != (tu_string)0xff) {
        pcVar1 = (char *)((ulong)local_c0 | 1);
      }
      pcVar1[2] = '\0';
      pcVar1[0] = '_';
      pcVar1[1] = 'y';
      local_a8 = local_a8 & 0xfe000000 | 0xffffff;
      (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
      if (local_c0[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_b0,(long)local_b8);
      }
    }
    gameswf::as_value::drop_refs((as_value *)local_a0);
  }
  if ((*(long *)(*(long *)puVar3 + 800) != 0) &&
     (*(long *)(*(long *)(*(long *)puVar3 + 800) + 8) == *(long *)(this + 8))) {
    _AdjustDialog(this,&local_84);
  }
  this[0x4c8] = (DlgItemInfo)0x1;
  uVar5 = System::CurrentTimeMillis();
  *(undefined4 *)(this + 0x4f8) = uVar5;
  uVar2 = *(uint *)(this + 0x428);
  if ((int)uVar2 < 1) {
    fVar15 = 0.0;
    plVar11 = *(long **)(this + 0x18);
  }
  else {
    lVar14 = 0;
    fVar15 = 0.0;
    do {
      local_a0[0] = local_a0[0] & 0xffff0000;
      plVar11 = *(long **)(*(long *)(this + 0x328) + lVar14);
      local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
      gameswf::tu_string::resize((tu_string *)local_c0,10);
      pcVar1 = local_b0;
      if (local_c0[0]._0_1_ != (tu_string)0xff) {
        pcVar1 = (char *)((ulong)local_c0 | 1);
      }
      *(undefined8 *)pcVar1 = s_textHeight_100c97b75._0_8_;
      pcVar1[7] = 'g';
      pcVar1[8] = 'h';
      pcVar1[9] = 't';
      pcVar1[10] = '\0';
      local_a8 = local_a8 & 0xfe000000 | 0xffffff;
      (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
      if (local_c0[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_b0,(long)local_b8);
      }
      dVar16 = (double)gameswf::as_value::to_number((as_value *)local_a0);
      gameswf::as_value::drop_refs((as_value *)local_a0);
      lVar14 = lVar14 + 8;
      fVar15 = fVar15 + (float)dVar16 + 15.0;
    } while ((ulong)uVar2 * 8 - lVar14 != 0);
    plVar11 = *(long **)(this + 0x18);
  }
  if (plVar11 != (long *)0x0) {
    (**(code **)(*plVar11 + 0xa0))();
    local_a0[0] = local_a0[0] & 0xffff0000;
    plVar11 = *(long **)(this + 0x2c0);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,10);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    *(undefined8 *)pcVar1 = s_textHeight_100c97b75._0_8_;
    pcVar1[7] = 'g';
    pcVar1[8] = 'h';
    pcVar1[9] = 't';
    pcVar1[10] = '\0';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar16 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    (**(code **)(**(long **)(this + 0x18) + 0x48))(fVar15 + (float)dVar16 + 10.0);
    gameswf::as_value::drop_refs((as_value *)local_a0);
  }
  plVar11 = (long *)RenderFX::Find(*(RenderFX **)(*(long *)puVar3 + 0x28),"btnScroll",
                                   *(character **)(this + 8));
  if (plVar11 != (long *)0x0) {
    local_a0[0] = local_a0[0] & 0xffff0000;
    plVar12 = *(long **)(this + 0x290);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar12 + 0x40))(plVar12,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar16 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,2);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    pcVar1[2] = '\0';
    pcVar1[0] = '_';
    pcVar1[1] = 'y';
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar17 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
    gameswf::tu_string::resize((tu_string *)local_c0,7);
    pcVar1 = local_b0;
    if (local_c0[0]._0_1_ != (tu_string)0xff) {
      pcVar1 = (char *)((ulong)local_c0 | 1);
    }
    builtin_strncpy(pcVar1,"_height",8);
    local_a8 = local_a8 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar11 + 0x40))(plVar11,local_c0,local_a0);
    if (local_c0[0]._0_1_ == (tu_string)0xff) {
      gameswf::free_internal(local_b0,(long)local_b8);
    }
    dVar18 = (double)gameswf::as_value::to_number((as_value *)local_a0);
    if ((float)dVar16 + 2.0 < (float)dVar17 + (float)dVar18) {
      gameswf::as_value::set_double((as_value *)local_a0,(double)((float)dVar16 - (float)dVar17));
      local_c0[0] = CONCAT22(local_c0[0]._2_2_,1);
      gameswf::tu_string::resize((tu_string *)local_c0,7);
      pcVar1 = local_b0;
      if (local_c0[0]._0_1_ != (tu_string)0xff) {
        pcVar1 = (char *)((ulong)local_c0 | 1);
      }
      builtin_strncpy(pcVar1,"_height",8);
      local_a8 = local_a8 & 0xfe000000 | 0xffffff;
      (**(code **)(*plVar11 + 0x38))(plVar11,local_c0,local_a0);
      if (local_c0[0]._0_1_ == (tu_string)0xff) {
        gameswf::free_internal(local_b0,(long)local_b8);
      }
    }
    gameswf::as_value::drop_refs((as_value *)local_a0);
  }
  iVar6 = Item::CanEquip((Item *)(this + 0x380));
  if ((iVar6 == 0) || (lVar14 = Item::GetProto((Item *)(this + 0x380)), lVar14 == 0)) {
    iVar6 = Item::CanUse((Item *)(this + 0x380),false);
    if (iVar6 == 0) {
      *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
      goto LAB_10024353c;
    }
    if (((byte)this[0x4ca] & 1) != 0) goto LAB_10024353c;
    lVar14 = *(long *)puVar3;
    uVar10 = *(undefined8 *)(this + 0x298);
    if (*(int *)(param_1 + 300) == 0) {
      iVar6 = 300;
    }
    else {
      iVar6 = 0x130;
    }
  }
  else {
    lVar14 = Item::GetProto((Item *)(this + 0x380));
    uVar2 = *(uint *)(lVar14 + 0x2c);
    lVar13 = *(long *)(this + 0x388);
    lVar14 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    ItemStorage::GetEquipSlotByType
              (*(ItemStorage **)(lVar14 + 0x8900),uVar2,(int *)local_c0,(int *)local_a0);
    if (local_c0[0] < 0x1d1) {
      lVar9 = *(long *)(*(long *)(lVar14 + 0x8900) + (ulong)local_c0[0] * 8 + 0x70);
      bVar4 = false;
      if (lVar9 != 0) {
        bVar4 = *(long *)(lVar9 + 8) == lVar13;
      }
    }
    else {
      bVar4 = false;
    }
    if ((((local_a0[0] != 0xffffffff) && (local_a0[0] < 0x1d1)) &&
        (lVar14 = *(long *)(*(long *)(lVar14 + 0x8900) + (ulong)local_a0[0] * 8 + 0x70), lVar14 != 0
        )) && (*(long *)(lVar14 + 8) == lVar13)) {
      bVar4 = true;
    }
    if (bVar4) {
      *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
      if (((byte)this[0x4ca] & 1) != 0) goto LAB_10024353c;
      iVar6 = 0x12e;
    }
    else {
      if (((byte)this[0x4ca] & 1) != 0) goto LAB_10024353c;
      iVar6 = 0x12d;
    }
    lVar14 = *(long *)puVar3;
    uVar10 = *(undefined8 *)(this + 0x298);
  }
  uVar7 = CStringManager::GetString(iVar6);
  BaseMenu::SetSWFText((BaseMenu *)(lVar14 + 8),uVar10,uVar7,0,0,0);
LAB_10024353c:
  if (this[0x4ca] == (DlgItemInfo)0x1) {
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
    lVar14 = *(long *)(this + 0x298);
    *(undefined1 *)(lVar14 + 0x103) = 1;
    pDVar8 = this + 0x4b0;
    if ((char)this[0x4c7] < '\0') {
      pDVar8 = *(DlgItemInfo **)pDVar8;
    }
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)puVar3 + 8),lVar14,pDVar8,0,0,0);
  }
  (**(code **)(*(long *)this + 0x88))(this,1,1);
  return;
}



// ==== _AdjustDialog @ 100244a4c ====

/* DlgItemInfo::_AdjustDialog(float&) */

void __thiscall DlgItemInfo::_AdjustDialog(DlgItemInfo *this,float *param_1)

{
  float *pfVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  long *plVar9;
  long lVar10;
  int iVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  ItemStorage *this_00;
  int iVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  int local_d0 [2];
  int local_c8;
  undefined2 *local_c0;
  uint local_b8;
  int local_ac;
  undefined2 local_a8 [12];
  
  fVar18 = *param_1;
  fVar15 = (float)(**(code **)(**(long **)(this + 0x2b0) + 0x250))();
  fVar17 = _scaling_Y;
  fVar16 = _scaling_X;
  iVar8 = _SCREEN_HEIGHT;
  iVar14 = _SCREEN_WIDTH;
  local_a8[0] = 0;
  if (*param_1 * 20.0 <= 0.0) {
    fVar15 = (float)(**(code **)(**(long **)(this + 8) + 0x250))();
  }
  else {
    fVar15 = (fVar18 + fVar15 / 20.0) * 20.0;
  }
  iVar7 = _IsDevice_iPad();
  pfVar1 = &_scaling_X;
  if (iVar7 == 0) {
    pfVar1 = &_scaling_Y;
  }
  iVar7 = (int)(*pfVar1 * 10.0);
  plVar9 = *(long **)(this + 0x2b0);
  if (((*(byte *)(*(long *)(this + 0x290) + 0x103) & 1) == 0) &&
     ((*(byte *)((long)plVar9 + 0x103) & 1) == 0)) {
    fVar18 = (float)(**(code **)(*plVar9 + 0x250))();
    iVar7 = (int)(fVar18 / 20.0 + 0.5);
    plVar9 = *(long **)(this + 0x2b0);
  }
  iVar14 = (int)((float)iVar14 / (fVar16 * 3.0));
  if (*(char *)((long)plVar9 + 0x103) == '\x01') {
    lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    this_00 = *(ItemStorage **)(lVar10 + 0x8900);
    if (this_00 != (ItemStorage *)0x0) {
      local_d0[0] = -1;
      local_ac = -1;
      lVar10 = Item::GetProto((Item *)(this + 0x380));
      if (lVar10 != 0) {
        lVar10 = Item::GetProto((Item *)(this + 0x380));
        ItemStorage::GetEquipSlotByType(this_00,*(uint *)(lVar10 + 0x2c),local_d0,&local_ac);
      }
      if ((local_d0[0] != -1) && (local_ac != -1)) {
        fVar16 = (float)_SCREEN_WIDTH;
        if (*(int *)(this + 0x508) < (int)(fVar16 / (_scaling_X * 4.0))) {
          iVar11 = -10;
        }
        else if ((int)((float)(_SCREEN_WIDTH * 3) / (_scaling_X * 4.0)) < *(int *)(this + 0x508)) {
          iVar11 = ((int)(fVar16 / _scaling_X) - iVar14) + -0x1e;
        }
        else {
          iVar11 = ((int)(fVar16 / (_scaling_X + _scaling_X)) - iVar14 / 2) + -10;
        }
        *(int *)(this + 0x508) = iVar11;
      }
    }
  }
  iVar6 = _SCREEN_HEIGHT;
  iVar5 = (int)(fVar15 / 20.0 + 0.5) - iVar7;
  iVar3 = *(int *)(this + 0x508);
  iVar4 = ((int)((float)_SCREEN_WIDTH / _scaling_X + 0.5) - iVar3) + -0x19;
  iVar11 = (iVar3 - iVar14) + -0x19;
  if (iVar14 <= iVar4) {
    iVar11 = iVar3 + 0x19;
  }
  iVar3 = *(int *)(this + 0x50c);
  if ((float)iVar3 <= (float)iVar8 / (fVar17 + fVar17)) {
    iVar8 = _IsDevice_iPad();
    pfVar1 = &_scaling_X;
    if (iVar8 == 0) {
      pfVar1 = &_scaling_Y;
    }
    iVar5 = (int)((float)iVar6 / *pfVar1 + 0.5) - iVar5;
    iVar8 = *(int *)(this + 0x50c);
    if (iVar5 <= *(int *)(this + 0x50c)) {
      iVar8 = iVar5;
    }
    fVar16 = (float)iVar8;
    uVar12 = 3;
    uVar13 = 1;
  }
  else {
    fVar16 = (float)(iVar3 - iVar5);
    if (iVar3 - iVar5 == 0 || iVar3 < iVar5) {
      fVar16 = 20.0;
    }
    uVar12 = 4;
    uVar13 = 2;
  }
  iVar8 = _SCREEN_HEIGHT;
  if (iVar14 <= iVar4) {
    uVar12 = uVar13;
  }
  fVar17 = fVar16;
  if ((*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 800) + 8) == *(long *)(this + 8)) &&
     (fVar17 = 25.0, 25.0 <= fVar16)) {
    iVar14 = _IsDevice_iPad();
    pfVar1 = &_scaling_X;
    if (iVar14 == 0) {
      pfVar1 = &_scaling_Y;
    }
    fVar18 = *pfVar1;
    fVar15 = (float)ItemProtoDisplayImpl::GetPropWinHeight(*(ItemProtoDisplayImpl **)(this + 0x500))
    ;
    fVar17 = (float)(**(code **)(**(long **)(this + 0x290) + 0x250))();
    fVar15 = fVar15 + fVar17 / 20.0;
    fVar17 = (float)iVar8 / fVar18 - fVar15;
    if (fVar16 + fVar15 <= (float)iVar8 / fVar18) {
      fVar17 = fVar16;
    }
  }
  gameswf::as_value::set_double((as_value *)local_a8,(double)iVar11);
  plVar9 = *(long **)(this + 8);
  local_d0[0] = CONCAT22(local_d0[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_d0,2);
  puVar2 = local_c0;
  if (local_d0[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined2 *)((ulong)local_d0 | 1);
  }
  *(undefined1 *)(puVar2 + 1) = 0;
  *puVar2 = 0x785f;
  local_b8 = local_b8 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar9 + 0x38))(plVar9,local_d0,local_a8);
  if (local_d0[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_c0,(long)local_c8);
  }
  gameswf::as_value::set_double((as_value *)local_a8,(double)fVar17);
  plVar9 = *(long **)(this + 8);
  local_d0[0] = CONCAT22(local_d0[0]._2_2_,1);
  gameswf::tu_string::resize((tu_string *)local_d0,2);
  puVar2 = local_c0;
  if (local_d0[0]._0_1_ != (tu_string)0xff) {
    puVar2 = (undefined2 *)((ulong)local_d0 | 1);
  }
  *(undefined1 *)(puVar2 + 1) = 0;
  *puVar2 = 0x795f;
  local_b8 = local_b8 & 0xfe000000 | 0xffffff;
  (**(code **)(*plVar9 + 0x38))(plVar9,local_d0,local_a8);
  if (local_d0[0]._0_1_ == (tu_string)0xff) {
    gameswf::free_internal(local_c0,(long)local_c8);
  }
  plVar9 = *(long **)(this + 0x20);
  if (plVar9 != (long *)0x0) {
    (**(code **)(*plVar9 + 0x38))(plVar9,uVar12,0);
    (**(code **)(**(long **)(this + 0x20) + 0x48))(*(long **)(this + 0x20),0x19,iVar7 + 0xf);
    (**(code **)(**(long **)(this + 0x20) + 0x18))();
  }
  gameswf::as_value::drop_refs((as_value *)local_a8);
  return;
}



// ==== SetItemInfoAndShow @ 100243e94 ====

/* WARNING: Heritage AFTER dead removal. Example location: x0 : 0x000100244014 */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: register */
/* DlgItemInfo::SetItemInfoAndShow(Item&, int, int, bool, void (*)(void*), void*, void (*)(void*),
   void*) */

DlgItemInfo __thiscall
DlgItemInfo::SetItemInfoAndShow
          (DlgItemInfo *this,Item *param_1,int param_2,int param_3,bool param_4,
          _func_void_void_ptr *param_5,void *param_6,_func_void_void_ptr *param_7,void *param_8)

{
  bool bVar1;
  DlgItemInfo DVar2;
  bool bVar3;
  bool bVar4;
  undefined *puVar5;
  bool bVar6;
  bool bVar7;
  ItemProtoDisplayImpl *this_00;
  long lVar8;
  DlgItemInfo *pDVar9;
  byte bVar10;
  int iVar11;
  undefined8 uVar12;
  long *plVar13;
  byte bVar14;
  long lVar15;
  ItemStorage *this_01;
  float fVar16;
  float fVar17;
  undefined8 uVar18;
  float fVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  uint local_2f8;
  float local_2f4;
  ItemPrototype aIStack_2f0 [392];
  void *local_168;
  char local_151;
  void *local_140;
  char local_129;
  void *local_100;
  char local_e9;
  void *local_d8;
  char local_c1;
  void *local_c0;
  void *local_b8;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  
  Item::operator==(param_1,(Item *)(this + 0x380));
  if ((int)this == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = (*(int *)(this + 0x508) - param_2) + 2U < 5 &&
            (*(int *)(this + 0x50c) - param_3) + 2U < 5;
  }
  *(int *)(this + 0x508) = param_2;
  *(int *)(this + 0x50c) = param_3;
  *(undefined8 *)(this + 0x4d8) = 0;
  *(undefined8 *)(this + 0x4d0) = 0;
  *(undefined8 *)(this + 0x4e8) = 0;
  *(undefined8 *)(this + 0x4e0) = 0;
  *(undefined8 *)(this + 0x4f0) = 0;
  fVar16 = (float)(**(code **)(**(long **)(this + 0x288) + 600))();
  ItemProtoDisplayImpl::GetPropWinHeight(*(ItemProtoDisplayImpl **)(this + 0x500));
  fVar17 = (float)(**(code **)(**(long **)(this + 0x288) + 0x250))();
  fVar19 = ((float)param_2 + 10.0) - fVar16 / 20.0;
  fVar16 = (float)param_2 + 43.0;
  if (0.0 <= fVar19) {
    fVar16 = fVar19;
  }
  iVar11 = (int)((float)_SCREEN_HEIGHT - fVar17 / 20.0);
  if (fVar17 / 20.0 + (float)(param_3 + -0xf) <= (float)_SCREEN_HEIGHT) {
    iVar11 = param_3 + -0xf;
  }
  fVar17 = (float)(int)fVar16 * 20.0 + (float)iVar11 * 20.0 * 0.0 + 0.0;
  if (3.4028235e+38 < ABS(fVar17)) {
    fVar17 = 0.0;
  }
  fVar16 = (float)iVar11 * 20.0 + (float)(int)fVar16 * 20.0 * 0.0 + 0.0;
  if (3.4028235e+38 < ABS(fVar16)) {
    fVar16 = 0.0;
  }
  lVar15 = *(long *)(this + 0x288);
  this_00 = *(ItemProtoDisplayImpl **)(lVar15 + 0xb8);
  if (this_00 == (ItemProtoDisplayImpl *)0x0) {
    this_00 = operator_new(0,0);
    uVar18 = _UNK_100d11bd8;
    uVar12 = _DAT_100d11bd0;
    *(undefined8 *)(this_00 + 8) = _UNK_100d11bd8;
    *(undefined8 *)this_00 = uVar12;
    *(undefined8 *)(this_00 + 0x18) = uVar18;
    *(undefined8 *)(this_00 + 0x10) = uVar12;
    *(undefined8 *)(this_00 + 0x2c) = 0;
    *(undefined8 *)(this_00 + 0x24) = 0;
    *(undefined8 *)(this_00 + 0x34) = 0;
    *(undefined4 *)(this_00 + 0x20) = 0x3f800000;
    *(undefined4 *)(this_00 + 0x30) = 0x3f800000;
    *(undefined8 *)(this_00 + 0x40) = 0;
    *(undefined8 *)(this_00 + 0x48) = 0;
    this_00[0x50] = (ItemProtoDisplayImpl)0x0;
    *(undefined8 *)(this_00 + 0x60) = 0;
    *(undefined8 *)(this_00 + 0x68) = 0;
    *(undefined8 *)(this_00 + 0x58) = 0;
    *(ItemProtoDisplayImpl **)(lVar15 + 0xb8) = this_00;
  }
  *(undefined8 *)(this_00 + 0x20) = DAT_100d09398;
  *(float *)(this_00 + 0x28) = fVar17;
  *(undefined8 *)(this_00 + 0x2c) = DAT_100d092c0;
  *(float *)(this_00 + 0x34) = fVar16;
  *(long *)(lVar15 + 0xa8) = *(long *)(lVar15 + 0xb8) + 0x20;
  *(undefined1 *)(lVar15 + 0x101) = 1;
  *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
  *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
  if ((param_4) &&
     (((this_00 = (ItemProtoDisplayImpl *)Item::CanUse(param_1,false), ((ulong)this_00 & 1) != 0 ||
       (this_00 = (ItemProtoDisplayImpl *)Item::CanEquip(param_1), ((ulong)this_00 & 1) != 0)) ||
      (this[0x4ca] == (DlgItemInfo)0x1)))) {
    if (*(int *)(param_1 + 0x2c) != 3) {
      *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 1;
      Item::CanEquip(param_1);
      lVar15 = *(long *)(this + 0x2b0);
      if ((int)this_00 == 0) goto LAB_100244144;
      *(undefined1 *)(lVar15 + 0x103) = 1;
    }
  }
  else {
    Item::CanEquip(param_1);
    if ((((int)this_00 == 0) || (((byte)this[0x512] & 1) != 0)) || (*(int *)(param_1 + 0x2c) == 3))
    {
      *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
      lVar15 = *(long *)(this + 0x2b0);
LAB_100244144:
      *(undefined1 *)(lVar15 + 0x103) = 0;
    }
    else {
      *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 1;
    }
  }
  ItemPrototype::ItemPrototype(aIStack_2f0);
  Object::operator=((Object *)(this + 0x380),(Object *)param_1);
  uVar18 = *(undefined8 *)(param_1 + 0x28);
  uVar12 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x3b0) = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x3a8) = uVar18;
  *(undefined8 *)(this + 0x3a0) = uVar12;
  std::string::operator=((string *)(this + 0x3b8),(string *)(param_1 + 0x38));
  uVar18 = *(undefined8 *)(param_1 + 0x58);
  uVar12 = *(undefined8 *)(param_1 + 0x50);
  uVar20 = *(undefined8 *)(param_1 + 0x60);
  uVar22 = *(undefined8 *)(param_1 + 0x78);
  uVar21 = *(undefined8 *)(param_1 + 0x70);
  *(undefined8 *)(this + 1000) = *(undefined8 *)(param_1 + 0x68);
  *(undefined8 *)(this + 0x3e0) = uVar20;
  *(undefined8 *)(this + 0x3f8) = uVar22;
  *(undefined8 *)(this + 0x3f0) = uVar21;
  *(undefined8 *)(this + 0x3d8) = uVar18;
  *(undefined8 *)(this + 0x3d0) = uVar12;
  uVar18 = *(undefined8 *)(param_1 + 0x88);
  uVar12 = *(undefined8 *)(param_1 + 0x80);
  uVar21 = *(undefined8 *)(param_1 + 0x98);
  uVar20 = *(undefined8 *)(param_1 + 0x90);
  uVar23 = *(undefined8 *)(param_1 + 0xa8);
  uVar22 = *(undefined8 *)(param_1 + 0xa0);
  uVar24 = *(undefined8 *)(param_1 + 0xb0);
  *(undefined8 *)(this + 0x438) = *(undefined8 *)(param_1 + 0xb8);
  *(undefined8 *)(this + 0x430) = uVar24;
  *(undefined8 *)(this + 0x428) = uVar23;
  *(undefined8 *)(this + 0x420) = uVar22;
  *(undefined8 *)(this + 0x418) = uVar21;
  *(undefined8 *)(this + 0x410) = uVar20;
  *(undefined8 *)(this + 0x408) = uVar18;
  *(undefined8 *)(this + 0x400) = uVar12;
  uVar18 = *(undefined8 *)(param_1 + 200);
  uVar12 = *(undefined8 *)(param_1 + 0xc0);
  uVar21 = *(undefined8 *)(param_1 + 0xd8);
  uVar20 = *(undefined8 *)(param_1 + 0xd0);
  uVar23 = *(undefined8 *)(param_1 + 0xe8);
  uVar22 = *(undefined8 *)(param_1 + 0xe0);
  uVar24 = *(undefined8 *)(param_1 + 0xec);
  *(undefined8 *)(this + 0x474) = *(undefined8 *)(param_1 + 0xf4);
  *(undefined8 *)(this + 0x46c) = uVar24;
  *(undefined8 *)(this + 0x468) = uVar23;
  *(undefined8 *)(this + 0x460) = uVar22;
  *(undefined8 *)(this + 0x458) = uVar21;
  *(undefined8 *)(this + 0x450) = uVar20;
  *(undefined8 *)(this + 0x448) = uVar18;
  *(undefined8 *)(this + 0x440) = uVar12;
  if (*(char *)(*(long *)(this + 0x2b0) + 0x103) != '\x01') goto LAB_10024432c;
  local_2f8 = 0xffffffff;
  local_2f4 = -NAN;
  lVar15 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar8 = Item::GetProto((Item *)(this + 0x380));
  if (lVar8 != 0) {
    this_01 = *(ItemStorage **)(lVar15 + 0x8900);
    lVar8 = Item::GetProto((Item *)(this + 0x380));
    ItemStorage::GetEquipSlotByType
              (this_01,*(uint *)(lVar8 + 0x2c),(int *)&local_2f4,(int *)&local_2f8);
  }
  puVar5 = PTR_s_instance_100f7db78;
  if (((uint)local_2f4 < 0x1d1) &&
     (lVar8 = *(long *)(*(long *)(lVar15 + 0x8900) + (ulong)(uint)local_2f4 * 8 + 0x70), lVar8 != 0)
     ) {
    bVar3 = false;
    bVar6 = *(long *)(this + 0x388) == *(long *)(lVar8 + 8);
  }
  else {
    bVar6 = false;
    bVar3 = true;
  }
  if (local_2f8 < 0x1d1) {
    lVar15 = *(long *)(*(long *)(lVar15 + 0x8900) + (ulong)local_2f8 * 8 + 0x70);
    bVar7 = lVar15 == 0;
    if (bVar7 || bVar6) {
      bVar6 = (bool)(!bVar7 | bVar6);
      bVar4 = bVar6;
      if ((bool)(bVar3 & bVar7)) goto LAB_1002442e8;
    }
    else {
      bVar6 = *(long *)(this + 0x388) == *(long *)(lVar15 + 8);
    }
LAB_1002442c8:
    bVar4 = true;
    if (bVar6) goto LAB_1002442e8;
    lVar15 = *(long *)PTR_s_instance_100f7db78;
    uVar12 = *(undefined8 *)(this + 0x298);
    this_00 = (ItemProtoDisplayImpl *)CStringManager::GetString(0x12d);
  }
  else {
    bVar4 = bVar6;
    if (!bVar3) goto LAB_1002442c8;
LAB_1002442e8:
    *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
    lVar15 = *(long *)puVar5;
    uVar12 = *(undefined8 *)(this + 0x298);
    iVar11 = 0x12d;
    if (bVar4) {
      iVar11 = 0x12e;
    }
    this_00 = (ItemProtoDisplayImpl *)CStringManager::GetString(iVar11);
  }
  BaseMenu::SetSWFText((BaseMenu *)(lVar15 + 8),uVar12,this_00,0,0,0);
LAB_10024432c:
  if (this[0x4ca] == (DlgItemInfo)0x1) {
    *(undefined1 *)(*(long *)(this + 0x290) + 0x103) = 1;
    lVar15 = *(long *)(this + 0x298);
    *(undefined1 *)(lVar15 + 0x103) = 1;
    pDVar9 = this + 0x4b0;
    if ((char)this[0x4c7] < '\0') {
      pDVar9 = *(DlgItemInfo **)pDVar9;
    }
    BaseMenu::SetSWFText((BaseMenu *)(*(long *)PTR_s_instance_100f7db78 + 8),lVar15,pDVar9,0,0,0);
  }
  plVar13 = *(long **)(this + 0x270);
  if (plVar13 == (long *)0x0) {
    bVar10 = 0;
    lVar15 = *(long *)(this + 0x278);
  }
  else {
    bVar10 = *(byte *)(plVar13 + 0x99);
    lVar15 = *(long *)(this + 0x278);
  }
  if (lVar15 == 0) {
    bVar14 = 0;
  }
  else {
    bVar14 = *(byte *)(lVar15 + 0x4c8);
  }
  if ((bVar10 & 1) != 0) {
    (**(code **)(*plVar13 + 0x88))(plVar13,0,0);
    if ((code *)plVar13[0x90] != (code *)0x0) {
      this_00 = (ItemProtoDisplayImpl *)plVar13[0x91];
      (*(code *)plVar13[0x90])(this_00);
    }
    *(undefined1 *)((long)plVar13 + 0x4ca) = 0;
    plVar13[0x91] = 0;
    plVar13[0x90] = 0;
    plVar13[0x95] = 0;
    plVar13[0x94] = 0;
    std::string::assign((char *)(plVar13 + 0x96));
    *(undefined1 *)(plVar13 + 0x99) = 0;
  }
  if ((bVar14 & 1) != 0) {
    plVar13 = *(long **)(this + 0x278);
    (**(code **)(*plVar13 + 0x88))(plVar13,0,0);
    if ((code *)plVar13[0x90] != (code *)0x0) {
      this_00 = (ItemProtoDisplayImpl *)plVar13[0x91];
      (*(code *)plVar13[0x90])(this_00);
    }
    *(undefined1 *)((long)plVar13 + 0x4ca) = 0;
    plVar13[0x91] = 0;
    plVar13[0x90] = 0;
    plVar13[0x95] = 0;
    plVar13[0x94] = 0;
    std::string::assign((char *)(plVar13 + 0x96));
    *(undefined1 *)(plVar13 + 0x99) = 0;
  }
  *(undefined4 *)(this + 0x4f8) = 0;
  if (*(code **)(this + 0x480) != (code *)0x0) {
    this_00 = *(ItemProtoDisplayImpl **)(this + 0x488);
    (**(code **)(this + 0x480))(this_00);
  }
  *(_func_void_void_ptr **)(this + 0x480) = param_7;
  *(void **)(this + 0x488) = param_8;
  *(_func_void_void_ptr **)(this + 0x490) = param_5;
  *(void **)(this + 0x498) = param_6;
  if (param_5 != (_func_void_void_ptr *)0x0) {
    if (!bVar1) {
      (**(code **)(*(long *)this + 0x88))(this,0,0);
      param_5 = *(_func_void_void_ptr **)(this + 0x490);
      param_6 = *(void **)(this + 0x498);
    }
    (*param_5)(param_6);
    *(undefined8 *)(this + 0x490) = 0;
    *(undefined8 *)(this + 0x498) = 0;
  }
  if (bVar1) {
    if ((*(byte *)(*(long *)(this + 0x288) + 0x103) & 1) == 0) {
      if ((*(long *)(*(long *)PTR_s_instance_100f7db78 + 800) != 0) &&
         (*(long *)(*(long *)(*(long *)PTR_s_instance_100f7db78 + 800) + 8) == *(long *)(this + 8)))
      {
        this_00 = *(ItemProtoDisplayImpl **)(this + 0x500);
        local_2f4 = (float)ItemProtoDisplayImpl::GetPropWinHeight(this_00);
        _AdjustDialog(this,&local_2f4);
      }
      this[0x4c8] = (DlgItemInfo)0x1;
      System::CurrentTimeMillis();
      *(int *)(this + 0x4f8) = (int)this_00;
      *(ulong *)(this + 0x378) = (ulong)*(uint *)(param_1 + 0x24);
      lVar15 = Item::GetProto(param_1);
      if (lVar15 == 0) {
        *(undefined8 *)(this + 0x370) = 0;
        CGameSession::SendQueryItemProto
                  (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(param_1 + 0x24),
                   *(uint *)(param_1 + 0x28),0x1c);
      }
      else {
        FUN_1000548d8(aIStack_2f0,lVar15);
        local_a8 = *(undefined4 *)(lVar15 + 0x248);
        local_94 = *(undefined4 *)(lVar15 + 0x25c);
        local_a4 = *(undefined4 *)(lVar15 + 0x24c);
        local_90 = *(undefined4 *)(lVar15 + 0x260);
        local_a0 = *(undefined4 *)(lVar15 + 0x250);
        local_8c = *(undefined4 *)(lVar15 + 0x264);
        local_9c = *(undefined4 *)(lVar15 + 0x254);
        local_88 = *(undefined4 *)(lVar15 + 0x268);
        local_98 = *(undefined4 *)(lVar15 + 600);
        local_84 = *(undefined4 *)(lVar15 + 0x26c);
        *(undefined8 *)(this + 0x370) = *(undefined8 *)(this + 0x378);
        ShowItemInfo(this,aIStack_2f0);
      }
    }
    else {
      this[0x4c8] = (DlgItemInfo)0x0;
      (**(code **)(*(long *)this + 0x88))(this,0,1);
      pDVar9 = this + 0x480;
      if (*(code **)pDVar9 != (code *)0x0) {
        (**(code **)pDVar9)(*(undefined8 *)(this + 0x488));
      }
      this[0x4ca] = (DlgItemInfo)0x0;
      *(undefined8 *)(this + 0x488) = 0;
      *(undefined8 *)pDVar9 = 0;
      *(undefined8 *)(this + 0x4a8) = 0;
      *(undefined8 *)(this + 0x4a0) = 0;
      std::string::assign((char *)(this + 0x4b0));
      this[0x4c8] = (DlgItemInfo)0x0;
      *(undefined8 *)pDVar9 = 0;
      *(undefined8 *)(this + 0x488) = 0;
      if (*(void **)(this + 0x4a8) != (void *)0x0) {
        operator_delete(*(void **)(this + 0x4a8));
      }
      this[0x4ca] = (DlgItemInfo)0x0;
      *(undefined8 *)(this + 0x370) = 0;
      *(undefined8 *)(this + 0x4a0) = 0;
      *(undefined8 *)(this + 0x4a8) = 0;
    }
  }
  else {
    this[0x4c8] = (DlgItemInfo)0x1;
    *(ulong *)(this + 0x378) = (ulong)*(uint *)(param_1 + 0x24);
    lVar15 = Item::GetProto(param_1);
    if (lVar15 == 0) {
      *(undefined8 *)(this + 0x370) = 0;
      CGameSession::SendQueryItemProto
                (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(param_1 + 0x24),
                 *(uint *)(param_1 + 0x28),0x1c);
    }
    else {
      FUN_1000548d8(aIStack_2f0,lVar15);
      local_a8 = *(undefined4 *)(lVar15 + 0x248);
      local_94 = *(undefined4 *)(lVar15 + 0x25c);
      local_a4 = *(undefined4 *)(lVar15 + 0x24c);
      local_90 = *(undefined4 *)(lVar15 + 0x260);
      local_a0 = *(undefined4 *)(lVar15 + 0x250);
      local_8c = *(undefined4 *)(lVar15 + 0x264);
      local_9c = *(undefined4 *)(lVar15 + 0x254);
      local_88 = *(undefined4 *)(lVar15 + 0x268);
      local_98 = *(undefined4 *)(lVar15 + 600);
      local_84 = *(undefined4 *)(lVar15 + 0x26c);
      *(undefined8 *)(this + 0x370) = *(undefined8 *)(this + 0x378);
      ShowItemInfo(this,aIStack_2f0);
    }
  }
  DVar2 = this[0x4c8];
  if (local_c0 != (void *)0x0) {
    local_b8 = local_c0;
    operator_delete(local_c0);
  }
  if (local_c1 < '\0') {
    operator_delete(local_d8);
  }
  if (local_e9 < '\0') {
    operator_delete(local_100);
  }
  if (local_129 < '\0') {
    operator_delete(local_140);
  }
  if (local_151 < '\0') {
    operator_delete(local_168);
  }
  return DVar2;
}



// ==== GetItemList @ 10024a2ac ====

/* DlgItemList::GetItemList(Item**, ItemSlot, unsigned int, unsigned int) */

int DlgItemList::GetItemList(long *param_1,uint param_2,uint param_3,uint param_4)

{
  long lVar1;
  long lVar2;
  ItemStorage *this;
  int iVar3;
  Item *this_00;
  uint local_58;
  uint local_54;
  
  if (((*(ObjectMgr **)PTR_s_instance_100f7dbe0 == (ObjectMgr *)0x0) ||
      (lVar1 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar1 == 0)) ||
     (this = *(ItemStorage **)(lVar1 + 0x8900), this == (ItemStorage *)0x0)) {
    iVar3 = 0;
  }
  else {
    if ((param_2 < 0x1d1) && (*(long *)(this + (ulong)param_2 * 8 + 0x70) != 0)) {
      *param_1 = *(long *)(this + (ulong)param_2 * 8 + 0x70);
      iVar3 = 1;
    }
    else {
      iVar3 = 0;
    }
    lVar1 = 0x118;
    do {
      this_00 = *(Item **)(this + lVar1);
      if ((this_00 != (Item *)0x0) && (lVar2 = Item::GetProto(this_00), lVar2 != 0)) {
        lVar2 = Item::GetProto(this_00);
        ItemStorage::GetEquipSlotByType
                  (this,*(uint *)(lVar2 + 0x2c),(int *)&local_54,(int *)&local_58);
        lVar2 = Item::GetProto(this_00);
        if (((param_2 == local_54) || (param_2 == local_58)) &&
           (((param_3 >> (ulong)(*(uint *)(lVar2 + 4) & 0x1f) & 1) != 0 &&
            ((param_4 >> (ulong)(*(uint *)(lVar2 + 8) & 0x1f) & 1) != 0)))) {
          param_1[iVar3] = (long)this_00;
          iVar3 = iVar3 + 1;
        }
      }
      lVar1 = lVar1 + 8;
    } while (lVar1 != 0x4d8);
  }
  return iVar3;
}



// ==== Show @ 1002169d4 ====

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* DlgFittingRoom::Show(bool, Item*, bool) */

void __thiscall DlgFittingRoom::Show(DlgFittingRoom *this,bool param_1,Item *param_2,bool param_3)

{
  bool bVar1;
  uint uVar2;
  undefined2 *puVar3;
  undefined4 uVar4;
  float fVar5;
  undefined8 uVar6;
  unkbyte9 Var7;
  uint uVar8;
  int iVar9;
  long lVar10;
  CTableCache *pCVar11;
  ulong uVar12;
  int *piVar13;
  int iVar14;
  long lVar15;
  DlgFittingRoom *pDVar16;
  character *this_00;
  long *plVar17;
  ItemStorage *this_01;
  undefined1 extraout_b0;
  undefined1 extraout_b0_00;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  undefined1 extraout_var_02;
  undefined1 extraout_var_03;
  undefined1 extraout_var_04;
  undefined1 extraout_var_05;
  undefined1 extraout_var_06;
  undefined1 extraout_var_07;
  undefined1 extraout_var_08;
  undefined1 extraout_var_09;
  undefined1 extraout_var_10;
  undefined1 extraout_var_11;
  undefined1 extraout_var_12;
  undefined1 auVar18 [16];
  undefined1 auVar19 [16];
  int local_5d4;
  undefined2 local_5d0 [2];
  int local_5cc;
  int local_5c8;
  void *local_448;
  char local_431;
  void *local_420;
  char local_409;
  void *local_3e0;
  char local_3c9;
  void *local_3b8;
  char local_3a1;
  void *local_3a0;
  void *local_398;
  undefined2 local_360 [2];
  int local_35c;
  uint local_358;
  undefined2 *local_350;
  uint local_348;
  void *local_1d8;
  char local_1c1;
  void *local_1b0;
  char local_199;
  void *local_170;
  char local_159;
  void *local_148;
  char local_131;
  void *local_130;
  ulong local_f0;
  undefined8 uStack_e8;
  undefined4 local_e0;
  undefined8 local_dc;
  undefined8 uStack_d4;
  undefined8 local_cc;
  undefined8 uStack_c4;
  int local_bc;
  undefined4 uStack_b8;
  int iStack_b4;
  int iStack_b0;
  undefined4 local_ac;
  int iStack_a8;
  undefined8 uStack_a4;
  undefined8 local_9c;
  int local_88;
  int local_84 [5];
  
  if (((param_1) && (param_2 != (Item *)0x0)) && (lVar10 = Item::GetProto(param_2), lVar10 != 0)) {
    this_01 = *(ItemStorage **)(*(long *)(this + 0x2e8) + 0x8900);
    lVar10 = Item::GetProto(param_2);
    ItemStorage::GetEquipSlotByType(this_01,*(uint *)(lVar10 + 0x2c),local_84,&local_88);
    if ((local_84[0] == -1) && (local_88 == -1)) {
      return;
    }
    if (local_84[0] != -1) {
      local_88 = local_84[0];
    }
    (&DAT_100f842b4)[(long)local_88 * 3] = *(undefined4 *)(param_2 + 0x24);
    iVar9 = *(int *)(this + 0x2f8);
    *(int *)(this + 0x2f8) = iVar9 + 1;
    (&DAT_100f842b8)[(long)local_88 * 3] = iVar9 + 1;
    local_ac = 0;
    iStack_a8 = 0;
    iStack_b0 = 0;
    local_bc = 0;
    uStack_b8 = 0;
    lVar10 = *(long *)(this + 0x2e8);
    lVar15 = *(long *)(lVar10 + 0x18);
    local_e0 = *(undefined4 *)(lVar15 + 0x13c);
    uVar6 = *(undefined8 *)(lVar15 + 0x90);
    Var7 = *(unkbyte9 *)(lVar15 + 0x88);
    uVar4 = (undefined4)uVar6;
    auVar18._4_4_ = uVar4;
    auVar18._0_4_ = uVar4;
    auVar18._8_4_ = uVar4;
    auVar18._12_4_ = uVar4;
    auVar19[9] = (char)((ulong)uVar6 >> 8);
    auVar19._0_9_ = *(unkbyte9 *)(lVar15 + 0x88);
    auVar19[10] = (char)((ulong)uVar6 >> 0x10);
    auVar19[0xb] = (char)((ulong)uVar6 >> 0x18);
    auVar19[0xc] = (char)((ulong)uVar6 >> 0x20);
    auVar19[0xd] = (char)((ulong)uVar6 >> 0x28);
    auVar19[0xe] = (char)((ulong)uVar6 >> 0x30);
    auVar19[0xf] = (char)((ulong)uVar6 >> 0x38);
    auVar19 = NEON_ext(auVar19,auVar18,0xc,1);
    uStack_e8 = CONCAT17(auVar19[7],
                         CONCAT16(auVar19[6],
                                  CONCAT15(auVar19[5],
                                           CONCAT14(auVar19[4],(int)((unkuint9)Var7 >> 0x20)))));
    local_f0 = CONCAT17(auVar19[3],
                        CONCAT16(auVar19[2],CONCAT15(auVar19[1],CONCAT14(auVar19[0],(int)Var7))));
    local_dc = *(undefined8 *)(lVar15 + 0x98);
    uStack_d4 = CONCAT44(*(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xa4),
                         *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xa0));
    local_cc = CONCAT44(*(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xac),
                        *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xa8));
    uStack_c4 = CONCAT44(*(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xb4),
                         *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xb0));
    iStack_b4 = *(int *)(*(long *)(lVar10 + 0x18) + 200);
    uStack_a4 = CONCAT44(*(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xd0),
                         *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xcc));
    local_9c = CONCAT44(*(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xd8),
                        *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xd4));
    pCVar11 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    ItemPrototype::ItemPrototype((ItemPrototype *)local_360);
    uVar8 = (**(code **)(*(long *)pCVar11 + 0x18))
                      (pCVar11,*(undefined4 *)(*(long *)(*(long *)(this + 0x2e8) + 0x18) + 0xb8),
                       local_360);
    uVar6 = DAT_100d12be0;
    uVar2 = 0;
    if (local_358 - 8 < 6) {
      uVar2 = uVar8;
    }
    lVar10 = *(long *)(this + 0x2e8);
    iVar9 = *(int *)(*(long *)(lVar10 + 0x18) + 0xb8);
    if ((uVar2 & 1) == 0) {
      piVar13 = &iStack_a8;
      uStack_b8 = *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0xc0);
      local_ac = *(undefined4 *)(*(long *)(lVar10 + 0x18) + 0x6c);
      iVar14 = *(int *)(*(long *)(lVar10 + 0x18) + 0x70);
      local_bc = iVar9;
    }
    else {
      piVar13 = &iStack_b0;
      iVar14 = iVar9;
    }
    *piVar13 = iVar14;
    if (0 < *(int *)(this + 0x2f8)) {
      iVar9 = 1;
      do {
        if (iVar9 == DAT_100f842b8) {
          bVar1 = false;
          lVar10 = 0;
LAB_100216f20:
          uVar12 = (**(code **)(*(long *)pCVar11 + 0x18))
                             (pCVar11,(&DAT_100f842b4)[lVar10 * 3],local_360);
          if ((uVar12 & 1) != 0) {
            if (local_35c == 4) {
              iStack_a8 = 0;
              if (local_358 == 5) {
                if (iStack_b0 == 0 && iStack_b4 == 0) {
                  local_ac = (undefined4)uVar6;
                  iStack_a8 = (int)((ulong)uVar6 >> 0x20);
                }
                else {
                  iStack_b4 = 0;
                  iStack_b0 = 0;
                  local_bc = 0;
                  uStack_b8 = 0;
                  local_ac = 0;
                  iStack_a8 = 0;
                }
              }
            }
            else if (local_35c == 2) {
              if (iStack_b0 != 0 || iStack_b4 != 0) {
                iStack_b4 = 0;
                iStack_b0 = 0;
                local_bc = 0;
                uStack_b8 = 0;
                local_ac = 0;
                iStack_a8 = 0;
              }
              if (local_358 - 8 < 6) {
                local_bc = 0;
                uStack_b8 = 0;
                iStack_b0 = (&DAT_100f842b4)[lVar10 * 3];
                iStack_b4 = 0;
                local_ac = 0;
                iStack_a8 = 0;
                goto LAB_100216ce4;
              }
              if (local_358 - 0x10 < 5) {
                uStack_b8 = (&DAT_100f842b4)[lVar10 * 3];
                local_bc = 0;
                local_ac = 0;
                iStack_a8 = 0;
                iStack_b4 = 0;
                iStack_b0 = 0;
              }
              else if (local_358 < 7) {
                local_bc = (&DAT_100f842b4)[lVar10 * 3];
                uStack_b8 = 0;
                iStack_b4 = 0;
                iStack_b0 = 0;
                local_ac = 0;
                iStack_a8 = 0;
              }
              else if (bVar1) {
                local_ac = 0;
                iStack_a8 = 0;
              }
            }
            if ((&DAT_100f842b0)[lVar10 * 3] != 0) {
              *(undefined4 *)((long)&local_f0 + (long)(int)(&DAT_100f842b0)[lVar10 * 3] * 4) =
                   (&DAT_100f842b4)[lVar10 * 3];
            }
          }
        }
        else {
          if (iVar9 == _DAT_100f842c4) {
            bVar1 = false;
            lVar10 = 1;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f842d0) {
            bVar1 = false;
            lVar10 = 2;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f842dc) {
            bVar1 = false;
            lVar10 = 3;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f842e8) {
            bVar1 = false;
            lVar10 = 4;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f842f4) {
            bVar1 = false;
            lVar10 = 5;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84300) {
            bVar1 = false;
            lVar10 = 6;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f8430c) {
            bVar1 = false;
            lVar10 = 7;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84318) {
            bVar1 = false;
            lVar10 = 8;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84324) {
            bVar1 = false;
            lVar10 = 9;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84330) {
            bVar1 = false;
            lVar10 = 10;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f8433c) {
            bVar1 = false;
            lVar10 = 0xb;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84348) {
            bVar1 = false;
            lVar10 = 0xc;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84354) {
            bVar1 = false;
            lVar10 = 0xd;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84360) {
            bVar1 = true;
            lVar10 = 0xe;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f8436c) {
            bVar1 = false;
            lVar10 = 0xf;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84378) {
            bVar1 = false;
            lVar10 = 0x10;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84384) {
            bVar1 = false;
            lVar10 = 0x11;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f84390) {
            bVar1 = false;
            lVar10 = 0x12;
            goto LAB_100216f20;
          }
          if (iVar9 == _DAT_100f8439c) {
            bVar1 = false;
            lVar10 = 0x13;
            goto LAB_100216f20;
          }
        }
LAB_100216ce4:
        bVar1 = iVar9 < *(int *)(this + 0x2f8);
        iVar9 = iVar9 + 1;
      } while (bVar1);
    }
    ItemPrototype::ItemPrototype((ItemPrototype *)local_5d0);
    iVar9 = (**(code **)(*(long *)pCVar11 + 0x18))(pCVar11,uStack_b8,local_5d0);
    if (((iVar9 != 0) && (local_5cc == 4)) && (local_5c8 == 5)) {
      local_ac = (undefined4)DAT_100d12be0;
      iStack_a8 = (int)((ulong)DAT_100d12be0 >> 0x20);
    }
    CAvatarModel::GenerateApperance
              (*(undefined8 *)(this + 0x2f0),&local_f0,0xffffffff,0xffffffff,0,0,"idle");
    if (local_3a0 != (void *)0x0) {
      local_398 = local_3a0;
      operator_delete(local_3a0);
    }
    if (local_3a1 < '\0') {
      operator_delete(local_3b8);
    }
    if (local_3c9 < '\0') {
      operator_delete(local_3e0);
    }
    if (local_409 < '\0') {
      operator_delete(local_420);
    }
    if (local_431 < '\0') {
      operator_delete(local_448);
    }
    if (local_130 != (void *)0x0) {
      operator_delete(local_130);
    }
    if (local_131 < '\0') {
      operator_delete(local_148);
    }
    if (local_159 < '\0') {
      operator_delete(local_170);
    }
    if (local_199 < '\0') {
      operator_delete(local_1b0);
    }
    if (local_1c1 < '\0') {
      operator_delete(local_1d8);
    }
    local_f0 = local_f0 & 0xffffffff00000000;
    local_5d4 = 0;
    this_00 = *(character **)(this + 0x260);
    if (this_00 != (character *)0x0) {
      lVar10 = gameswf::character::get_world_matrix(this_00);
      fVar5 = *(float *)(lVar10 + 8);
      lVar10 = gameswf::character::get_world_matrix(*(character **)(this + 0x260));
      iVar9 = DisplayLayout::GetCenteredStageViewport
                        (this_00,(int)(fVar5 / 20.0 + 0.5),
                         (int)(*(float *)(lVar10 + 0x14) / 20.0 + 0.5),0x9f,0xaa,(int *)&local_f0,
                         &local_5d4);
      if (iVar9 != 0) {
        Hero::SetPreviewCamViewport(*(Hero **)(this + 0x2e8),(int)local_f0,local_5d4,0x9f,0xaa);
        goto LAB_100216c2c;
      }
    }
    local_5d0[0] = 0;
    plVar17 = *(long **)(this + 8);
    local_360[0] = 1;
    gameswf::tu_string::resize((tu_string *)local_360,2);
    puVar3 = local_350;
    if (local_360[0]._0_1_ != (ItemPrototype)0xff) {
      puVar3 = (undefined2 *)((ulong)local_360 | 1);
    }
    *(undefined1 *)(puVar3 + 1) = 0;
    *puVar3 = 0x785f;
    local_348 = local_348 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar17 + 0x40))(plVar17,local_360,local_5d0);
    if (local_360[0]._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_350,(long)(int)local_358);
    }
    gameswf::as_value::to_number((as_value *)local_5d0);
    plVar17 = *(long **)(this + 8);
    local_360[0] = 1;
    gameswf::tu_string::resize((tu_string *)local_360,2);
    puVar3 = local_350;
    if (local_360[0]._0_1_ != (ItemPrototype)0xff) {
      puVar3 = (undefined2 *)((ulong)local_360 | 1);
    }
    *(undefined1 *)(puVar3 + 1) = 0;
    *puVar3 = 0x795f;
    local_348 = local_348 & 0xfe000000 | 0xffffff;
    (**(code **)(*plVar17 + 0x40))(plVar17,local_360,local_5d0);
    if (local_360[0]._0_1_ == (ItemPrototype)0xff) {
      gameswf::free_internal(local_350,(long)(int)local_358);
    }
    gameswf::as_value::to_number((as_value *)local_5d0);
    Hero::SetPreviewCamViewport
              (*(Hero **)(this + 0x2e8),
               (int)((float)(double)CONCAT17(extraout_var_11,
                                             CONCAT16(extraout_var_09,
                                                      CONCAT15(extraout_var_07,
                                                               CONCAT14(extraout_var_05,
                                                                        CONCAT13(extraout_var_03,
                                                                                 CONCAT12(
                                                  extraout_var_01,CONCAT11(extraout_var,extraout_b0)
                                                  )))))) + -8.0),
               (int)((float)(double)CONCAT17(extraout_var_12,
                                             CONCAT16(extraout_var_10,
                                                      CONCAT15(extraout_var_08,
                                                               CONCAT14(extraout_var_06,
                                                                        CONCAT13(extraout_var_04,
                                                                                 CONCAT12(
                                                  extraout_var_02,
                                                  CONCAT11(extraout_var_00,extraout_b0_00))))))) +
                    12.0),0x9f,0xaa);
    gameswf::as_value::drop_refs((as_value *)local_5d0);
  }
  else {
    pDVar16 = this + 0x2a8;
    RenderFX::GotoFrame(*(RenderFX **)(*(long *)(this + 0x2a0) + 0x20),*(character **)(this + 0x280)
                        ,"released",false);
    if ((char)this[0x2bf] < '\0') {
      pDVar16 = *(DlgFittingRoom **)pDVar16;
    }
    BaseMenu::SetSWFText(*(BaseMenu **)(this + 0x2a0),*(undefined8 *)(this + 0x2d0),pDVar16,0,0,0);
    (**(code **)(**(long **)(this + 0x2e8) + 0x368))
              (*(long **)(this + 0x2e8),*(undefined8 *)(this + 0x2f0),0xffffffff,0,1);
  }
LAB_100216c2c:
  if (!param_1) {
    ResetFittingRoomPos(this);
  }
  *(bool *)(*(long *)(this + 600) + 0x103) = param_1;
  DlgBase::Show((DlgBase *)this,param_1,param_3);
  return;
}



// ==== _AdjustControlPad @ 100222abc ====

/* DlgGoodsDesc::_AdjustControlPad(Item&, DlgGoodsDesc::eStyle) */

void __thiscall DlgGoodsDesc::_AdjustControlPad(DlgGoodsDesc *this,Item *param_1,int param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined8 uVar3;
  ItemPrototype *pIVar4;
  long lVar5;
  undefined1 uVar6;
  uint *puVar7;
  ulong uVar8;
  int *piVar9;
  undefined8 uVar10;
  long lVar11;
  ItemStorage *pIVar12;
  uint local_48;
  uint local_44;
  
  if (param_3 < 5) {
    if (param_3 < 2) {
      if (param_3 != 0) {
        if (param_3 != 1) {
          return;
        }
LAB_100222c1c:
        *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
        *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 1;
        iVar2 = Item::CanEquip(param_1);
        if (((iVar2 == 0) || (lVar11 = Item::GetProto(param_1), lVar11 == 0)) ||
           (lVar11 = Item::GetProto(param_1), *(int *)(lVar11 + 4) == 3)) {
          *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 0;
        }
        else {
          local_48 = 0xffffffff;
          local_44 = 0xffffffff;
          lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          lVar5 = Item::GetProto(param_1);
          if (lVar5 == 0) {
LAB_100223170:
            uVar6 = 0;
          }
          else {
            pIVar12 = *(ItemStorage **)(lVar11 + 0x8900);
            lVar5 = Item::GetProto(param_1);
            ItemStorage::GetEquipSlotByType
                      (pIVar12,*(uint *)(lVar5 + 0x2c),(int *)&local_44,(int *)&local_48);
            if ((local_44 < 0x1d1) &&
               (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_44 * 8 + 0x70) != 0)) {
LAB_100223168:
              uVar6 = 1;
            }
            else {
              if (0x1d0 < local_48) goto LAB_100223170;
              uVar6 = 0;
              if (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_48 * 8 + 0x70) != 0)
              goto LAB_100223168;
            }
          }
          *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = uVar6;
          *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
          *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 1;
          lVar11 = *(long *)PTR_s_instance_100f7db78;
          uVar10 = *(undefined8 *)(this + 0x2b0);
          uVar3 = CStringManager::GetString(0x24e);
          BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
        }
        pIVar4 = (ItemPrototype *)Item::GetProto(param_1);
        if (pIVar4 == (ItemPrototype *)0x0) {
          return;
        }
        if (*(int *)(pIVar4 + 4) != 7) {
          return;
        }
        local_44 = 0;
        iVar2 = BusinessSkillData::BusinessSkillLearnState
                          (*(BusinessSkillData **)PTR_s_instance_100f7db40,pIVar4,(int *)&local_44);
        *(bool *)(*(long *)(this + 0x288) + 0x103) = iVar2 == 0;
        if (*(int *)(pIVar4 + 0x20) != 0) {
          return;
        }
        *(undefined1 *)(*(long *)(this + 0x2a0) + 0x103) = 1;
        *(undefined1 *)(*(long *)(this + 0x4a0) + 0x103) = 1;
        *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
        lVar11 = *(long *)(this + 0x2a8);
        goto LAB_1002230b4;
      }
      *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
    }
    else {
      if (param_3 != 2) {
        if (param_3 == 3) goto LAB_100222c1c;
        if (param_3 != 4) {
          return;
        }
        *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 1;
        *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 1;
        lVar11 = *(long *)PTR_s_instance_100f7db78;
        uVar10 = *(undefined8 *)(this + 0x4b0);
        uVar3 = CStringManager::GetString(0x2fc);
        BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
        iVar2 = Item::CanEquip(param_1);
        if (((iVar2 == 0) || (lVar11 = Item::GetProto(param_1), lVar11 == 0)) ||
           (lVar11 = Item::GetProto(param_1), *(int *)(lVar11 + 4) == 3)) goto LAB_1002230b0;
LAB_100222da8:
        lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        pIVar12 = *(ItemStorage **)(lVar11 + 0x8900);
        lVar5 = Item::GetProto(param_1);
        ItemStorage::GetEquipSlotByType
                  (pIVar12,*(uint *)(lVar5 + 0x2c),(int *)&local_44,(int *)&local_48);
        if ((0x1d0 < local_44) ||
           (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_44 * 8 + 0x70) == 0)) {
          if (0x1d0 < local_48) {
            uVar6 = 0;
            goto LAB_100222fd8;
          }
          uVar6 = 0;
          if (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_48 * 8 + 0x70) == 0)
          goto LAB_100222fd8;
        }
        uVar6 = 1;
LAB_100222fd8:
        *(undefined1 *)(*(long *)(this + 0x4a0) + 0x103) = uVar6;
        return;
      }
      *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 1;
    }
    *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
    *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 0;
    lVar11 = *(long *)(this + 0x4c0);
  }
  else {
    if (param_3 < 8) {
      if (1 < param_3 - 6U) {
        if (param_3 != 5) {
          return;
        }
        *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
        *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 1;
        *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
        iVar2 = Item::CanEquip(param_1);
        if (((iVar2 != 0) && (lVar11 = Item::GetProto(param_1), lVar11 != 0)) &&
           (lVar11 = Item::GetProto(param_1), *(int *)(lVar11 + 4) != 3)) {
          lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          pIVar12 = *(ItemStorage **)(lVar11 + 0x8900);
          lVar5 = Item::GetProto(param_1);
          ItemStorage::GetEquipSlotByType
                    (pIVar12,*(uint *)(lVar5 + 0x2c),(int *)&local_44,(int *)&local_48);
          if ((0x1d0 < local_44) ||
             (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_44 * 8 + 0x70) == 0)) {
            if (0x1d0 < local_48) {
              uVar6 = 0;
              goto LAB_1002232dc;
            }
            uVar6 = 0;
            if (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_48 * 8 + 0x70) == 0)
            goto LAB_1002232dc;
          }
          uVar6 = 1;
LAB_1002232dc:
          *(undefined1 *)(*(long *)(this + 0x4a0) + 0x103) = uVar6;
          *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 1;
          lVar11 = *(long *)PTR_s_instance_100f7db78;
          uVar10 = *(undefined8 *)(this + 0x4b0);
          uVar3 = CStringManager::GetString(0x24e);
          BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
          return;
        }
        *(undefined1 *)(*(long *)(this + 0x4a0) + 0x103) = 0;
        lVar11 = *(long *)(this + 0x4b8);
        goto LAB_1002230b4;
      }
LAB_100222d0c:
      *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4a8) + 0x103) = 1;
      lVar11 = *(long *)(this + 0x4b0);
      *(undefined1 *)(lVar11 + 0x103) = 1;
      lVar5 = *(long *)PTR_s_instance_100f7db78;
      if (param_3 == 6) {
        iVar2 = 0x371;
LAB_100222d70:
        uVar3 = CStringManager::GetString(iVar2);
        BaseMenu::SetSWFText((BaseMenu *)(lVar5 + 8),lVar11,uVar3,0,0,0);
      }
      else {
        if (param_3 == 7) {
          iVar2 = 0x355;
          goto LAB_100222d70;
        }
        uVar3 = CStringManager::GetString(0x36e);
        BaseMenu::SetSWFText((BaseMenu *)(lVar5 + 8),lVar11,uVar3,0,0,0);
        lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        uVar8 = (ulong)*(uint *)(lVar11 + 0x7eb4);
        if (0 < (int)*(uint *)(lVar11 + 0x7eb4)) {
          piVar9 = (int *)(lVar11 + 0x768);
          do {
            if (piVar9[-6] == *(int *)(this + 0x600)) {
              if (*piVar9 == 0) {
                *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 0;
              }
              break;
            }
            piVar9 = piVar9 + 0x1c;
            uVar8 = uVar8 - 1;
          } while (uVar8 != 0);
        }
      }
      iVar2 = Item::CanEquip(param_1);
      if ((iVar2 != 0) && (lVar11 = Item::GetProto(param_1), lVar11 != 0)) goto LAB_100222da8;
    }
    else {
      if (param_3 != 8) {
        if (param_3 != 9) {
          return;
        }
        goto LAB_100222d0c;
      }
      *(undefined1 *)(*(long *)(this + 0x410) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4a8) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4b0) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 1;
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
      *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
      puVar1 = PTR_s_instance_100f7db78;
      lVar11 = *(long *)PTR_s_instance_100f7db78;
      uVar10 = *(undefined8 *)(this + 0x4d0);
      uVar3 = CStringManager::GetString(0x36e);
      BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
      lVar11 = *(long *)puVar1;
      uVar10 = *(undefined8 *)(this + 0x4b0);
      uVar3 = CStringManager::GetString(0x354);
      BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
      lVar11 = *(long *)puVar1;
      uVar10 = *(undefined8 *)(this + 0x2b0);
      uVar3 = CStringManager::GetString(0x354);
      BaseMenu::SetSWFText((BaseMenu *)(lVar11 + 8),uVar10,uVar3,0,0,0);
      puVar1 = PTR_s_instance_100f7dbe0;
      lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
      uVar8 = (ulong)*(uint *)(lVar11 + 0x7eb4);
      if (0 < (int)*(uint *)(lVar11 + 0x7eb4)) {
        puVar7 = (uint *)(lVar11 + 0x76c);
        do {
          if (puVar7[-7] == *(uint *)(this + 0x600)) {
            if (puVar7[-1] == 0) {
              *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
              *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 1;
              *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
            }
            if (*(ulong *)(lVar11 + 8) == ((ulong)*puVar7 | 0x20a00000000)) {
              *(undefined1 *)(*(long *)(this + 0x288) + 0x103) = 0;
              *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 1;
              *(undefined1 *)(*(long *)(this + 0x4c0) + 0x103) = 0;
              *(undefined1 *)(*(long *)(this + 0x4b8) + 0x103) = 1;
              *(undefined1 *)(*(long *)(this + 0x4a8) + 0x103) = 0;
              *(undefined1 *)(*(long *)(this + 0x4b0) + 0x103) = 0;
            }
            break;
          }
          puVar7 = puVar7 + 0x1c;
          uVar8 = uVar8 - 1;
        } while (uVar8 != 0);
      }
      if (*(char *)(*(long *)(this + 0x4c0) + 0x103) == '\x01') {
        *(undefined1 *)(*(long *)(this + 0x498) + 0x103) = 0;
      }
      iVar2 = Item::CanEquip(param_1);
      if (((iVar2 != 0) && (lVar11 = Item::GetProto(param_1), lVar11 != 0)) &&
         (lVar11 = Item::GetProto(param_1), *(int *)(lVar11 + 4) != 3)) {
        lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)puVar1);
        pIVar12 = *(ItemStorage **)(lVar11 + 0x8900);
        lVar5 = Item::GetProto(param_1);
        ItemStorage::GetEquipSlotByType
                  (pIVar12,*(uint *)(lVar5 + 0x2c),(int *)&local_44,(int *)&local_48);
        if ((0x1d0 < local_44) ||
           (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_44 * 8 + 0x70) == 0)) {
          if (0x1d0 < local_48) {
            uVar6 = 0;
            goto LAB_1002232b4;
          }
          uVar6 = 0;
          if (*(long *)(*(long *)(lVar11 + 0x8900) + (ulong)local_48 * 8 + 0x70) == 0)
          goto LAB_1002232b4;
        }
        uVar6 = 1;
LAB_1002232b4:
        lVar11 = 0x2a0;
        if (*(char *)(*(long *)(this + 0x4c0) + 0x103) == '\0') {
          lVar11 = 0x4a0;
        }
        *(undefined1 *)(*(long *)(this + lVar11) + 0x103) = uVar6;
        return;
      }
      if (*(char *)(*(long *)(this + 0x4c0) + 0x103) == '\x01') {
        lVar11 = *(long *)(this + 0x2a0);
        goto LAB_1002230b4;
      }
    }
LAB_1002230b0:
    lVar11 = *(long *)(this + 0x4a0);
  }
LAB_1002230b4:
  *(undefined1 *)(lVar11 + 0x103) = 0;
  return;
}



// ==== Update @ 10022414c ====

/* WARNING: Type propagation algorithm not settling */
/* DlgGoodsDesc::Update(int) */

void __thiscall DlgGoodsDesc::Update(DlgGoodsDesc *this,int param_1)

{
  bool bVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  CTableCache *pCVar5;
  CTableCache *pCVar6;
  char *pcVar7;
  DlgGoodsDesc DVar8;
  long *plVar9;
  undefined4 *puVar10;
  long lVar11;
  byte bVar12;
  ItemStorage *this_00;
  DlgBase *this_01;
  DlgItemInfo *this_02;
  byte bVar13;
  DlgGoodsDesc *pDVar14;
  DlgGoodsDesc *pDVar15;
  Item *pIVar16;
  ulong uVar17;
  DlgItemInfo *this_03;
  undefined4 uVar18;
  DlgItemInfo *this_04;
  Item *pIVar19;
  DlgItemInfo *this_05;
  Item aIStack_630 [256];
  Item aIStack_530 [256];
  uint local_430 [6];
  int local_418;
  int local_414;
  undefined4 local_404;
  undefined4 local_3d8;
  int iStack_3d4;
  char local_3c1;
  void *local_3c0;
  char local_3a9;
  void *local_3a8;
  char local_391;
  void *local_2a8;
  char local_291;
  void *local_280;
  char local_269;
  void *local_240;
  char local_229;
  void *local_218;
  char local_201;
  void *local_200;
  void *local_1f8;
  uint local_1c0 [4];
  void *local_1b0;
  char local_199;
  void *local_180;
  char local_169;
  int local_158;
  undefined4 auStack_110 [40];
  ulong local_70;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  DlgBase::Update((DlgBase *)this,param_1);
  if ((this[0x60a] == (DlgGoodsDesc)0x1) &&
     (iVar4 = *(int *)(this + 0x60c), *(int *)(this + 0x60c) = iVar4 + -1, iVar4 < 1)) {
    this[0x5ec] = (DlgGoodsDesc)0x0;
    *(undefined4 *)(this + 0x4e0) = 0;
    this[0x6c0] = (DlgGoodsDesc)0x0;
    *(undefined2 *)(this + 0x609) = 0;
    for (pDVar14 = *(DlgGoodsDesc **)(this + 0x260); pDVar14 != this + 600;
        pDVar14 = *(DlgGoodsDesc **)(pDVar14 + 8)) {
      (**(code **)**(undefined8 **)(pDVar14 + 0x10))(*(undefined8 **)(pDVar14 + 0x10),this + 0x4e8);
    }
    if (*(long *)(this + 0x268) != 0) {
      pDVar14 = *(DlgGoodsDesc **)(this + 0x260);
      plVar9 = *(long **)(*(long *)(this + 600) + 8);
      lVar11 = *(long *)pDVar14;
      *(long **)(lVar11 + 8) = plVar9;
      *plVar9 = lVar11;
      *(undefined8 *)(this + 0x268) = 0;
      while (pDVar14 != this + 600) {
        pDVar15 = *(DlgGoodsDesc **)(pDVar14 + 8);
        operator_delete(pDVar14);
        pDVar14 = pDVar15;
      }
    }
    *(undefined4 *)(this + 0x4e4) = 0;
    (**(code **)(*(long *)this + 0x88))(this,0,1);
  }
  if (((((*(byte *)(*(long *)(this + 0x2a0) + 0x103) & 1) == 0) &&
       (*(char *)(*(long *)(this + 0x4a0) + 0x103) != '\x01')) || (this[0x609] != (DlgGoodsDesc)0x1)
      ) || ((((byte)this[0x608] & 1) != 0 ||
            (lVar11 = Item::GetProto((Item *)(this + 0x4e8)), lVar11 == 0)))) {
LAB_100224660:
    DVar8 = this[0x6c1];
  }
  else if (*(int *)(this + 0x514) == 7) {
    lVar11 = Item::GetProto((Item *)(this + 0x4e8));
    if (*(int *)(lVar11 + 0xec) == 1) {
      puVar10 = (undefined4 *)(lVar11 + 0xe8);
LAB_100224364:
      uVar18 = *puVar10;
    }
    else {
      lVar11 = Item::GetProto((Item *)(this + 0x4e8));
      if (*(int *)(lVar11 + 0x104) == 1) {
        puVar10 = (undefined4 *)(lVar11 + 0x100);
        goto LAB_100224364;
      }
      uVar18 = 0;
    }
    puVar2 = PTR_s_instance_100f7da60;
    pCVar5 = DatabaseMgr::GetTable<SpellPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    pCVar6 = DatabaseMgr::GetTable<Spell_Effect>(*(DatabaseMgr **)puVar2);
    SpellPrototype::SpellPrototype((SpellPrototype *)local_1c0);
    (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar18,local_1c0);
    iVar4 = 0;
    local_70 = 0;
    lVar11 = 0xb0;
    do {
      Spell_Effect::Spell_Effect((Spell_Effect *)local_430);
      (**(code **)(*(long *)pCVar6 + 0x18))
                (pCVar6,*(undefined4 *)((long)local_1c0 + lVar11),local_430);
      if (local_430[0] == 0) {
        bVar1 = false;
      }
      else {
        bVar1 = false;
        if ((local_418 == 0) && (local_414 == 10)) {
          *(undefined4 *)((long)&local_70 + (long)iVar4 * 4) = local_404;
          iVar4 = iVar4 + 1;
          bVar1 = true;
        }
      }
      if (local_391 < '\0') {
        operator_delete(local_3a8);
      }
      if (local_3a9 < '\0') {
        operator_delete(local_3c0);
      }
      if (local_3c1 < '\0') {
        operator_delete((void *)CONCAT44(iStack_3d4,local_3d8));
      }
      if (lVar11 == 0xc4) {
        bVar1 = true;
      }
      lVar11 = lVar11 + 4;
    } while (!bVar1);
    uVar17 = local_70 & 0xffffffff;
    if (((int)local_70 == 0) ||
       ((**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar17,local_1c0), local_158 == 0)) {
      iVar4 = 0;
    }
    else {
      SpellCreation::SpellCreation((SpellCreation *)local_430);
      pCVar5 = DatabaseMgr::GetTable<SpellCreation>(*(DatabaseMgr **)puVar2);
      (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,uVar17,local_430);
      iVar4 = iStack_3d4;
    }
    ItemPrototype::ItemPrototype((ItemPrototype *)local_430);
    if (iVar4 != 0) {
      pCVar5 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)puVar2);
      (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,iVar4,local_430);
    }
    Item::Item(aIStack_530);
    Item::Item(aIStack_630);
    if (iVar4 == 0) {
      DVar8 = (DlgGoodsDesc)0x0;
      this_01 = (DlgBase *)0x0;
    }
    else {
      Item::LoadFromItemProto(aIStack_530,(ItemPrototype *)local_430);
      this_01 = *(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x328);
      if (this_01 == (DlgBase *)0x0) {
        DVar8 = (DlgGoodsDesc)0x0;
      }
      else {
        DlgBase::SetShowEffectType((int)this_01,0);
        DlgItemInfo::SetItemInfoAndShow
                  ((DlgItemInfo *)this_01,aIStack_530,0,0,false,(_func_void_void_ptr *)0x0,
                   (void *)0x0,(_func_void_void_ptr *)0x0,(void *)0x0);
        DVar8 = (DlgGoodsDesc)0x1;
        (**(code **)(*(long *)this_01 + 0x88))(this_01,0,1);
      }
    }
    _AdjustDialogCompare(this,this_01,(DlgBase *)0x0);
    if ((bool)DVar8) {
      DlgBase::SetShowEffectOffset((int)this_01,0x19);
      DlgBase::ResetShowEffect(this_01);
      pcVar7 = (char *)CStringManager::GetString(0x5b1);
      DlgItemInfo::SetTopDetailInfo((DlgItemInfo *)this_01,pcVar7);
      (**(code **)(*(long *)this_01 + 0x88))(this_01,1,1);
    }
    if (*(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x328) != (DlgBase *)0x0) {
      DlgBase::RegisterDependence
                ((DlgBase *)this,*(DlgBase **)(*(long *)PTR_s_instance_100f7db78 + 0x328));
    }
    this[0x608] = DVar8;
    Item::~Item(aIStack_630);
    Item::~Item(aIStack_530);
    if (local_200 != (void *)0x0) {
      local_1f8 = local_200;
      operator_delete(local_200);
    }
    if (local_201 < '\0') {
      operator_delete(local_218);
    }
    if (local_229 < '\0') {
      operator_delete(local_240);
    }
    if (local_269 < '\0') {
      operator_delete(local_280);
    }
    if (local_291 < '\0') {
      operator_delete(local_2a8);
    }
    if (local_169 < '\0') {
      operator_delete(local_180);
    }
    if (-1 < local_199) goto LAB_100224660;
    operator_delete(local_1b0);
    DVar8 = this[0x6c1];
  }
  else {
    iVar4 = Item::CanEquip((Item *)(this + 0x4e8));
    if ((iVar4 == 0) ||
       ((lVar11 = Item::GetProto((Item *)(this + 0x4e8)), lVar11 != 0 &&
        (lVar11 = Item::GetProto((Item *)(this + 0x4e8)), *(int *)(lVar11 + 4) == 3))))
    goto LAB_100224744;
    lVar11 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    this_00 = *(ItemStorage **)(lVar11 + 0x8900);
    if (this_00 == (ItemStorage *)0x0) goto LAB_100224660;
    local_430[0] = 0xffffffff;
    local_1c0[0] = 0xffffffff;
    lVar11 = Item::GetProto((Item *)(this + 0x4e8));
    puVar2 = PTR_s_instance_100f7db78;
    if (lVar11 == 0) {
      _AdjustDialogCompare(this,(DlgBase *)0x0,(DlgBase *)0x0);
LAB_1002247f0:
      bVar12 = 0;
      bVar13 = 0;
    }
    else {
      lVar11 = Item::GetProto((Item *)(this + 0x4e8));
      ItemStorage::GetEquipSlotByType
                (this_00,*(uint *)(lVar11 + 0x2c),(int *)local_430,(int *)local_1c0);
      if (local_430[0] < 0x1d1) {
        pIVar16 = *(Item **)(this_00 + (ulong)local_430[0] * 8 + 0x70);
        if (pIVar16 == (Item *)0x0) goto LAB_100224800;
        this_04 = *(DlgItemInfo **)(*(long *)puVar2 + 0x328);
      }
      else {
        pIVar16 = (Item *)0x0;
LAB_100224800:
        this_04 = (DlgItemInfo *)0x0;
      }
      if (local_1c0[0] < 0x1d1) {
        pIVar19 = *(Item **)(this_00 + (ulong)local_1c0[0] * 8 + 0x70);
        if (pIVar19 == (Item *)0x0) goto LAB_10022482c;
        this_02 = *(DlgItemInfo **)(*(long *)puVar2 + 0x330);
      }
      else {
        pIVar19 = (Item *)0x0;
LAB_10022482c:
        this_02 = (DlgItemInfo *)0x0;
      }
      if (this_04 == (DlgItemInfo *)0x0) {
        this_03 = (DlgItemInfo *)0x0;
      }
      else {
        DlgBase::SetShowEffectType((int)this_04,0);
        DlgItemInfo::SetItemInfoAndShow
                  (this_04,pIVar16,0,0,false,(_func_void_void_ptr *)0x0,(void *)0x0,
                   (_func_void_void_ptr *)0x0,(void *)0x0);
        (**(code **)(*(long *)this_04 + 0x88))(this_04,0,1);
        this_03 = this_04;
      }
      if (this_02 == (DlgItemInfo *)0x0) {
        _AdjustDialogCompare(this,(DlgBase *)this_03,(DlgBase *)0x0);
        if (this_04 == (DlgItemInfo *)0x0) goto LAB_1002247f0;
        this_05 = (DlgItemInfo *)0x0;
LAB_100224924:
        DlgBase::SetShowEffectOffset((int)this_03,0x19);
        DlgBase::ResetShowEffect((DlgBase *)this_03);
        (**(code **)(*(long *)this_03 + 0x88))(this_03,1,1);
        bVar13 = 1;
        bVar12 = 1;
        if (this_02 == (DlgItemInfo *)0x0) {
          bVar12 = 0;
          goto LAB_1002249a4;
        }
      }
      else {
        DlgBase::SetShowEffectType((int)this_02,0);
        DlgItemInfo::SetItemInfoAndShow
                  (this_02,pIVar19,0,0,false,(_func_void_void_ptr *)0x0,(void *)0x0,
                   (_func_void_void_ptr *)0x0,(void *)0x0);
        (**(code **)(*(long *)this_02 + 0x88))(this_02,0,1);
        _AdjustDialogCompare(this,(DlgBase *)this_03,(DlgBase *)this_02);
        this_05 = this_02;
        if (this_04 != (DlgItemInfo *)0x0) goto LAB_100224924;
        bVar12 = 0;
      }
      bVar13 = bVar12;
      DlgBase::SetShowEffectOffset((int)this_05,0x19);
      DlgBase::ResetShowEffect((DlgBase *)this_05);
      (**(code **)(*(long *)this_05 + 0x88))(this_05,1,1);
      bVar12 = 1;
    }
LAB_1002249a4:
    lVar11 = *(long *)puVar2;
    if (*(DlgBase **)(lVar11 + 0x328) != (DlgBase *)0x0) {
      DlgBase::RegisterDependence((DlgBase *)this,*(DlgBase **)(lVar11 + 0x328));
      lVar11 = *(long *)puVar2;
    }
    if (*(DlgBase **)(lVar11 + 0x330) != (DlgBase *)0x0) {
      DlgBase::RegisterDependence((DlgBase *)this,*(DlgBase **)(lVar11 + 0x330));
    }
    this[0x608] = (DlgGoodsDesc)(bVar13 | bVar12);
    DVar8 = this[0x6c1];
  }
  if (((((byte)DVar8 & 1) != 0) || (this[0x6c0] != (DlgGoodsDesc)0x1)) ||
     (*(DlgItemInfo **)(this + 0x6b8) == (DlgItemInfo *)0x0)) goto LAB_100224744;
  uVar3 = DlgItemInfo::GetVisible(*(DlgItemInfo **)(this + 0x6b8));
  if (*(long *)(this + 0x6b8) == 0 || (uVar3 & 1) != 0) {
LAB_10022473c:
    DVar8 = (DlgGoodsDesc)0x0;
  }
  else {
    DlgBase::SetShowEffectType((int)*(long *)(this + 0x6b8),0);
    iVar4 = DlgItemInfoGem::SetGemInfoAndShow
                      (*(DlgItemInfoGem **)(this + 0x6b8),(Item *)(this + 0x4e8),0,0,false,
                       (_func_void_void_ptr *)0x0,(void *)0x0,(_func_void_void_ptr *)0x0,
                       this + 0x6c4);
    (**(code **)(**(long **)(this + 0x6b8) + 0x88))(*(long **)(this + 0x6b8),0,1);
    if (iVar4 == 0) goto LAB_10022473c;
    _AdjustDialogGemInfo(this,*(DlgBase **)(this + 0x6b8));
    pDVar14 = this + 0x6b8;
    DlgBase::SetShowEffectOffset((int)*(undefined8 *)pDVar14,0x19);
    DlgBase::ResetShowEffect(*(DlgBase **)pDVar14);
    (**(code **)(**(long **)pDVar14 + 0x88))(*(long **)pDVar14,1,1);
    DVar8 = (DlgGoodsDesc)0x1;
  }
  this[0x6c1] = DVar8;
LAB_100224744:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_68) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== Update @ 100243708 ====

/* WARNING: Type propagation algorithm not settling */
/* DlgItemInfo::Update(int) */

void DlgItemInfo::Update(int param_1)

{
  bool bVar1;
  undefined1 uVar2;
  int iVar3;
  DlgBase *this;
  long *plVar4;
  long lVar5;
  int in_w1;
  DlgBase *pDVar6;
  DlgBase *pDVar7;
  undefined1 in_w4;
  ItemStorage *this_00;
  Item *pIVar8;
  DlgBase *pDVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  uint local_78;
  uint local_74;
  float local_70;
  float fStack_6c;
  
  this = (DlgBase *)(ulong)(uint)param_1;
  DlgBase::Update(this,in_w1);
  if ((((byte)this[0x510] & 1) == 0) && (((byte)this[0x513] & 1) == 0)) {
    *(undefined8 *)(this + 0x150) = *(undefined8 *)(*(long *)(this + 0x18) + 8);
    return;
  }
  if ((((byte)this[0x514] & 1) == 0) && (this[0x513] == (DlgBase)0x1)) {
    if (*(long *)(this + 0x280) == 0) {
      return;
    }
    plVar4 = *(long **)(this + 0x288);
    fVar13 = *(float *)(plVar4[0x15] + 8);
    fVar14 = *(float *)(plVar4[0x15] + 0x14);
    (**(code **)(*plVar4 + 0x260))(plVar4,&local_70);
    if ((*(byte *)(*(long *)(this + 0x280) + 0x4c8) & 1) != 0) {
      this[0x514] = (DlgBase)0x0;
      return;
    }
    fVar10 = (fStack_6c - local_70) / 20.0 + -20.0;
    fVar13 = fVar13 / 20.0;
    fVar12 = fVar13 - fVar10;
    fVar15 = 0.0;
    if (0.0 <= fVar12) {
      fVar15 = fVar12;
    }
    fVar13 = fVar13 + fVar10;
    if (fVar10 * -3.0 * 0.5 <= fVar12) {
      fVar13 = fVar15;
    }
    DlgBase::SetShowEffectType((int)*(long *)(this + 0x280),0);
    iVar3 = DlgItemInfoGem::SetGemInfoAndShow
                      (*(DlgItemInfoGem **)(this + 0x280),(Item *)(this + 0x380),(int)fVar13,
                       (int)(fVar14 / 20.0),(bool)in_w4,(_func_void_void_ptr *)0x0,(void *)0x0,
                       CloseInfoHero,this + 0x4f8);
    (**(code **)(**(long **)(this + 0x280) + 0x88))(*(long **)(this + 0x280),0,1);
    if (iVar3 != 0) {
      _AdjustDialogGemInfo((DlgItemInfo *)this,*(DlgBase **)(this + 0x280));
      DlgBase::SetShowEffectOffset((int)*(undefined8 *)(this + 0x280),0);
      DlgBase::ResetShowEffect(*(DlgBase **)(this + 0x280));
      (**(code **)(**(long **)(this + 0x280) + 0x88))(*(long **)(this + 0x280),1,1);
    }
    this[0x514] = (DlgBase)(iVar3 != 0);
    return;
  }
  if (this[0x510] == (DlgBase)0x0) {
    return;
  }
  if (((byte)this[0x511] & 1) != 0) {
    return;
  }
  if ((*(long *)(this + 0x270) == 0) && (*(long *)(this + 0x278) == 0)) {
    return;
  }
  lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  this_00 = *(ItemStorage **)(lVar5 + 0x8900);
  if (this_00 == (ItemStorage *)0x0) {
    return;
  }
  plVar4 = *(long **)(this + 0x288);
  fVar14 = *(float *)(plVar4[0x15] + 8) / 20.0;
  fVar13 = *(float *)(plVar4[0x15] + 0x14) / 20.0;
  (**(code **)(*plVar4 + 0x260))(plVar4,&local_70);
  fVar15 = (fStack_6c - local_70) / 20.0 + -20.0;
  local_78 = 0xffffffff;
  local_74 = 0xffffffff;
  lVar5 = Item::GetProto((Item *)(this + 0x380));
  if (lVar5 != 0) {
    lVar5 = Item::GetProto((Item *)(this + 0x380));
    ItemStorage::GetEquipSlotByType
              (this_00,*(uint *)(lVar5 + 0x2c),(int *)&local_74,(int *)&local_78);
    if (local_74 < 0x1d1) {
      bVar1 = false;
      lVar5 = *(long *)(this + 0x270);
      fVar10 = 0.0;
      if ((lVar5 == 0) ||
         (pIVar8 = *(Item **)(this_00 + (ulong)local_74 * 8 + 0x70), fVar10 = 0.0,
         pIVar8 == (Item *)0x0)) goto LAB_10024386c;
      if ((*(byte *)(lVar5 + 0x4c8) & 1) == 0) {
        fVar11 = fVar14 - fVar15;
        fVar12 = 0.0;
        if (0.0 <= fVar11) {
          fVar12 = fVar11;
        }
        fVar10 = fVar14 + fVar15;
        if (fVar15 * -3.0 * 0.5 <= fVar11) {
          fVar10 = fVar12;
        }
        DlgBase::SetShowEffectType((int)lVar5,0);
        SetItemInfoAndShow(*(DlgItemInfo **)(this + 0x270),pIVar8,(int)fVar10,(int)fVar13,false,
                           (_func_void_void_ptr *)0x0,(void *)0x0,CloseInfoHero,this + 0x4f8);
        bVar1 = true;
        (**(code **)(**(long **)(this + 0x270) + 0x88))(*(long **)(this + 0x270),0,1);
        goto LAB_10024386c;
      }
    }
  }
  bVar1 = false;
  fVar10 = 0.0;
LAB_10024386c:
  if ((((local_78 < 0x1d1) && (lVar5 = *(long *)(this + 0x278), lVar5 != 0)) &&
      (pIVar8 = *(Item **)(this_00 + (ulong)local_78 * 8 + 0x70), pIVar8 != (Item *)0x0)) &&
     ((*(byte *)(lVar5 + 0x4c8) & 1) == 0)) {
    fVar12 = (fVar14 + fVar15 * 2.0) - (float)_SCREEN_WIDTH;
    if (fVar12 <= fVar15 * 3.0 * 0.5) {
      if (fVar12 <= 0.0) {
        fVar10 = fVar14 + fVar15;
      }
      else {
        fVar10 = ((float)_SCREEN_WIDTH - fVar15) + -10.0;
      }
    }
    else {
      fVar10 = fVar10 - fVar15;
    }
    DlgBase::SetShowEffectType((int)lVar5,0);
    SetItemInfoAndShow(*(DlgItemInfo **)(this + 0x278),pIVar8,(int)fVar10,(int)fVar13,false,
                       (_func_void_void_ptr *)0x0,(void *)0x0,CloseInfoHero,this + 0x4f8);
    uVar2 = true;
    (**(code **)(**(long **)(this + 0x278) + 0x88))(*(long **)(this + 0x278),0,1);
  }
  else {
    uVar2 = false;
  }
  if (bVar1) {
    pDVar6 = *(DlgBase **)(this + 0x270);
  }
  else {
    pDVar6 = (DlgBase *)0x0;
  }
  if ((bool)uVar2) {
    pDVar7 = *(DlgBase **)(this + 0x278);
  }
  else {
    pDVar7 = (DlgBase *)0x0;
  }
  pDVar9 = this + 0x278;
  _AdjustDialogCompare((DlgItemInfo *)this,pDVar6,pDVar7);
  if (bVar1) {
    DlgBase::SetShowEffectOffset((int)*(undefined8 *)(this + 0x270),0);
    DlgBase::ResetShowEffect(*(DlgBase **)(this + 0x270));
    (**(code **)(**(long **)(this + 0x270) + 0x88))(*(long **)(this + 0x270),1,1);
  }
  if ((bool)uVar2) {
    DlgBase::SetShowEffectOffset((int)*(undefined8 *)pDVar9,0);
    DlgBase::ResetShowEffect(*(DlgBase **)pDVar9);
    (**(code **)(**(long **)pDVar9 + 0x88))(*(long **)pDVar9,1,1);
  }
  this[0x511] = (DlgBase)(bVar1 | uVar2);
  return;
}



