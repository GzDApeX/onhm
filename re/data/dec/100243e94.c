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
