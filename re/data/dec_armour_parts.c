// ==== GenerateApperance @ 100090740 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CAvatarModel::GenerateApperance(unsigned int, unsigned int, unsigned int, int, int, bool, char
   const*, ANIM_BLEND_FLAG) */

void __thiscall
CAvatarModel::GenerateApperance
          (CAvatarModel *this,undefined8 param_2_00,undefined4 param_2,undefined4 param_3,
          int param_4,undefined8 param_6,undefined8 param_7_00,undefined8 param_7,undefined4 param_9
          )

{
  ulong *puVar1;
  undefined *puVar2;
  CTableCache *pCVar3;
  ulong uVar4;
  undefined4 *puVar5;
  undefined1 auVar6 [16];
  CreatureDisplayInfoExtra aCStack_470 [4];
  uint local_46c;
  undefined8 local_468;
  undefined8 local_460;
  undefined8 uStack_458;
  undefined1 auStack_450 [16];
  uint local_440;
  undefined4 local_43c;
  uint local_438;
  undefined4 uStack_434;
  CreatureModelData aCStack_430 [4];
  uint local_42c;
  CreatureDisplayInfo aCStack_2d0 [4];
  undefined4 local_2cc;
  void *local_2b8;
  long local_2b0;
  char local_2a1;
  void *local_2a0;
  char local_289;
  undefined4 local_288;
  CreatureDisplayInfoExtra local_280;
  byte bStack_27f;
  byte bStack_27e;
  byte bStack_27d;
  byte bStack_27c;
  byte bStack_27b;
  byte bStack_27a;
  undefined1 uStack_279;
  byte bStack_278;
  byte bStack_277;
  byte bStack_276;
  byte bStack_275;
  byte bStack_274;
  byte bStack_273;
  byte bStack_272;
  byte bStack_271;
  uint local_270;
  undefined8 local_26c;
  undefined8 uStack_264;
  undefined8 local_25c;
  undefined8 uStack_254;
  ulong local_24c;
  ulong uStack_244;
  undefined8 local_23c;
  undefined8 uStack_234;
  undefined8 local_22c;
  long local_78;
  
  puVar2 = PTR_s_instance_100f7da60;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  pCVar3 = DatabaseMgr::GetTable<CreatureDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  CreatureDisplayInfo::CreatureDisplayInfo(aCStack_2d0);
  uVar4 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,param_2_00,aCStack_2d0);
  if ((uVar4 & 1) == 0) goto LAB_1000909c0;
  pCVar3 = DatabaseMgr::GetTable<CreatureModelData>(*(DatabaseMgr **)puVar2);
  CreatureModelData::CreatureModelData(aCStack_430);
  uVar4 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,local_2cc,aCStack_430);
  if ((uVar4 & 1) != 0) {
    if ((local_42c & 1) == 0) {
      pCVar3 = DatabaseMgr::GetTable<CreatureDisplayInfoExtra>(*(DatabaseMgr **)puVar2);
      CreatureDisplayInfoExtra::CreatureDisplayInfoExtra(aCStack_470);
      uVar4 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,local_288,aCStack_470);
      if ((uVar4 & 1) != 0) {
        local_270 = local_46c >> 4 & 0xf;
        local_24c = 0;
        uStack_234 = 0;
        local_22c = 0;
        local_280 = (CreatureDisplayInfoExtra)((byte)local_46c & (byte)_DAT_100d09b60);
        bStack_27c = (byte)(local_46c >> 8);
        bStack_27f = bStack_27c & (byte)((ulong)_DAT_100d09b60 >> 8);
        bStack_27b = (byte)(local_46c >> 0x10);
        bStack_27e = bStack_27b & (byte)((ulong)_DAT_100d09b60 >> 0x10);
        bStack_27a = (byte)(local_46c >> 0x18);
        bStack_27d = bStack_27a & (byte)((ulong)_DAT_100d09b60 >> 0x18);
        bStack_27c = bStack_27c & (byte)((ulong)_DAT_100d09b60 >> 0x20);
        bStack_27b = bStack_27b & (byte)((ulong)_DAT_100d09b60 >> 0x28);
        bStack_27a = bStack_27a & (byte)((ulong)_DAT_100d09b60 >> 0x30);
        bStack_278 = (byte)local_468 & (byte)_UNK_100d09b68;
        bStack_277 = (byte)((ulong)local_468 >> 8) & (byte)((ulong)_UNK_100d09b68 >> 8);
        bStack_276 = (byte)((ulong)local_468 >> 0x10) & (byte)((ulong)_UNK_100d09b68 >> 0x10);
        bStack_275 = (byte)((ulong)local_468 >> 0x18) & (byte)((ulong)_UNK_100d09b68 >> 0x18);
        bStack_274 = (byte)((ulong)local_468 >> 0x20) & (byte)((ulong)_UNK_100d09b68 >> 0x20);
        bStack_273 = (byte)((ulong)local_468 >> 0x28) & (byte)((ulong)_UNK_100d09b68 >> 0x28);
        bStack_272 = (byte)((ulong)local_468 >> 0x30) & (byte)((ulong)_UNK_100d09b68 >> 0x30);
        bStack_271 = (byte)((ulong)local_468 >> 0x38) & (byte)((ulong)_UNK_100d09b68 >> 0x38);
        uStack_279 = 0;
        auVar6 = NEON_ext(auStack_450,auStack_450,0xc,1);
        uStack_254 = auVar6._8_8_;
        local_25c = auVar6._0_8_;
        uStack_264 = uStack_458;
        local_26c = local_460;
        uStack_244 = (ulong)local_440;
        local_23c = CONCAT44(param_3,param_2);
        if (param_4 == 1) {
          puVar1 = &uStack_244;
          puVar5 = &local_43c;
        }
        else {
          puVar1 = &local_24c;
          puVar5 = &uStack_434;
          local_24c = (ulong)local_438;
        }
        *(undefined4 *)((long)puVar1 + 4) = *puVar5;
        GenerateApperance(this,&local_280,local_2cc,param_6,param_9,param_7_00,param_7);
      }
    }
    else {
      LoadModelAndAnimator(this,aCStack_430,0,0,"idle");
      if (*(long *)(this + 0x80) != 0) {
        if (local_2a1 < '\0') {
          if (local_2b0 != 0) goto LAB_100090934;
        }
        else if (local_2a1 != '\0') {
LAB_100090934:
          _sprintf((char *)&local_280,"texture/%s");
          Model::ChangeTexture((Model *)this,"item",(char *)&local_280,0);
        }
        if ((local_42c & 9) == 9) {
          pCVar3 = DatabaseMgr::GetTable<CreatureDisplayInfoExtra>(*(DatabaseMgr **)puVar2);
          CreatureDisplayInfoExtra::CreatureDisplayInfoExtra(&local_280);
          uVar4 = (**(code **)(*(long *)pCVar3 + 0x18))(pCVar3,local_288,&local_280);
          if (((uVar4 & 1) != 0) && (local_270 != 0)) {
            ChangeEqOnCreature(this,local_270,local_2cc,1);
          }
        }
      }
    }
  }
  FUN_100092214(aCStack_430);
LAB_1000909c0:
  if (local_289 < '\0') {
    operator_delete(local_2a0);
  }
  if (local_2a1 < '\0') {
    operator_delete(local_2b8);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_78) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== GenerateApperance @ 100090a78 ====

/* WARNING: Type propagation algorithm not settling */
/* CAvatarModel::GenerateApperance(AvatarPlayerFeature&, int, int, ANIM_BLEND_FLAG, bool, char
   const*) */

void CAvatarModel::GenerateApperance
               (Model *param_1,long param_2,ulong param_3,uint param_4,undefined8 param_5,
               undefined8 param_6,undefined8 param_7,undefined8 param_8)

{
  byte bVar1;
  undefined4 uVar2;
  char cVar3;
  uint uVar4;
  undefined *puVar5;
  bool bVar6;
  bool bVar7;
  byte bVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  CTableCache *pCVar13;
  ulong uVar14;
  char *pcVar15;
  char *pcVar16;
  void *pvVar17;
  CAvatarModel *extraout_x0;
  CMaterial *this;
  CAvatarModel *pCVar18;
  ulong uVar19;
  long *plVar20;
  undefined8 uVar21;
  undefined4 uVar22;
  int iVar23;
  int iVar24;
  uint uVar25;
  uint uVar26;
  ulong uVar27;
  bool local_921;
  ItemDisplayInfo local_920 [4];
  uint local_91c;
  void *local_910;
  char local_8f9;
  void *local_8f8;
  char local_8e1;
  void *local_8e0;
  char local_8c9;
  void *local_8c8;
  char local_8b1;
  CreatureModelData aCStack_8a0 [4];
  byte local_89c;
  char *******local_898 [2];
  char local_881;
  undefined8 local_740;
  undefined8 uStack_738;
  undefined8 uStack_730;
  undefined8 uStack_728;
  undefined8 local_720;
  undefined8 uStack_718;
  undefined8 uStack_710;
  undefined8 uStack_708;
  undefined8 local_700;
  undefined8 uStack_6f8;
  undefined8 uStack_6f0;
  undefined8 uStack_6e8;
  undefined8 local_6e0;
  undefined8 uStack_6d8;
  undefined8 uStack_6d0;
  undefined8 uStack_6c8;
  undefined8 local_6c0;
  undefined8 uStack_6b8;
  undefined8 uStack_6b0;
  undefined8 uStack_6a8;
  undefined8 local_6a0;
  undefined8 uStack_698;
  undefined8 uStack_690;
  undefined8 uStack_688;
  int local_678;
  short sStack_674;
  undefined2 uStack_672;
  char local_670;
  char acStack_478 [512];
  undefined4 local_278;
  uint uStack_274;
  long local_78;
  
  puVar5 = PTR_s_instance_100f7da60;
  local_78 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((int)param_3 == -1) {
    param_3 = (ulong)*(uint *)(param_1 + 0x2f8);
  }
  pCVar13 = DatabaseMgr::GetTable<CreatureModelData>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  CreatureModelData::CreatureModelData(aCStack_8a0);
  uVar14 = (**(code **)(*(long *)pCVar13 + 0x18))(pCVar13,param_3,aCStack_8a0);
  if (((uVar14 & 1) == 0) ||
     (LoadModelAndAnimator((CAvatarModel *)param_1,aCStack_8a0,param_5,param_6,param_7),
     *(long *)(param_1 + 0x80) == 0)) goto LAB_1000914cc;
  if ((local_89c & 6) != 0) {
    if (-1 < local_881) {
      local_898[0] = (char *******)local_898;
    }
    pcVar16 = acStack_478;
    _strcpy(acStack_478,(char *)local_898[0]);
    pcVar15 = _strrchr(acStack_478,0x2f);
    if (pcVar15 != (char *)0x0) {
      pcVar16 = pcVar15 + 1;
    }
    _strcpy((char *)&local_678,pcVar16);
    pcVar16 = _strrchr((char *)&local_678,0x2e);
    if (((pcVar16[-1] == 't') && (pcVar16[-2] == 'h')) && (pcVar15 = pcVar16 + -3, *pcVar15 == '_'))
    {
      *pcVar15 = '\0';
      pcVar16 = pcVar15;
    }
    if (((pcVar16[-2] == '_') && ((byte)pcVar16[-1] - 0x68 < 6)) &&
       ((1 << (ulong)((byte)pcVar16[-1] - 0x68 & 0x1f) & 0x31U) != 0)) {
      pcVar16[-2] = '\0';
    }
    if ((param_4 >> 1 & 1) != 0) {
      cVar3 = pcVar16[-3];
      uVar2 = *(undefined4 *)(param_2 + 0x14);
      if (IGM::s_isChangeOWOpen == '\x01') {
        *(undefined4 *)(param_2 + 0x14) = 0;
      }
      uStack_698 = 0;
      local_6a0 = 0;
      uStack_688 = 0;
      uStack_690 = 0;
      uStack_6b8 = 0;
      local_6c0 = 0;
      uStack_6a8 = 0;
      uStack_6b0 = 0;
      uStack_6d8 = 0;
      local_6e0 = 0;
      uStack_6c8 = 0;
      uStack_6d0 = 0;
      uStack_6f8 = 0;
      local_700 = 0;
      uStack_6e8 = 0;
      uStack_6f0 = 0;
      uStack_718 = 0;
      local_720 = 0;
      uStack_708 = 0;
      uStack_710 = 0;
      uStack_738 = 0;
      local_740 = 0;
      uStack_728 = 0;
      uStack_730 = 0;
      _sprintf((char *)&local_740,"%s_body_%02d.tga");
      SetBodyImage((CAvatarModel *)param_1,0,&local_740);
      if (*(int *)(param_2 + 4) == 0) {
        pcVar16 = (char *)0x0;
      }
      else {
        pcVar16 = (char *)&local_700;
        _sprintf(pcVar16,"%s_body_%02d_face_%02d.tga");
      }
      SetBodyImage((CAvatarModel *)param_1,1,pcVar16);
      if (((CONCAT26(uStack_672,CONCAT24(sStack_674,local_678)) == 0x6d5f6c65646e656d &&
            local_670 == '\0') ||
          (CONCAT26(uStack_672,CONCAT24(sStack_674,local_678)) == 0x665f6c65646e656d &&
           local_670 == '\0')) ||
         ((cVar3 != 'f' &&
          ((*(int *)(param_2 + 8) == 1 && (local_678 != 0x5f666c65 || sStack_674 != 0x6d)))))) {
        pcVar16 = (char *)0x0;
      }
      else {
        pcVar16 = (char *)&local_6c0;
        _sprintf(pcVar16,"%s_hair_a_%02d.tga");
      }
      SetBodyImage((CAvatarModel *)param_1,2,pcVar16);
      _sprintf(acStack_478,"texture/avatar/%s_hair_b_%02d.tga");
      Model::ChangeTexture(param_1,PTR_s_hair_b_100f83aa0,acStack_478,0);
      if ((CONCAT26(uStack_672,CONCAT24(sStack_674,local_678)) == 0x6d5f6c65646e656d &&
           local_670 == '\0') ||
         (CONCAT26(uStack_672,CONCAT24(sStack_674,local_678)) == 0x665f6c65646e656d &&
          local_670 == '\0')) {
        if (*(int *)(param_2 + 0x14) == 0) {
          bVar8 = 1;
        }
        else {
          pCVar13 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)puVar5);
          ItemDisplayInfo::ItemDisplayInfo(local_920);
          iVar9 = (**(code **)(*(long *)pCVar13 + 0x18))
                            (pCVar13,*(undefined4 *)(param_2 + 0x14),local_920);
          iVar24 = 0;
          if (99 < local_91c) {
            iVar24 = iVar9;
          }
          if (iVar24 == 1) {
            pCVar13 = DatabaseMgr::GetTable<ItemModelData>(*(DatabaseMgr **)puVar5);
            FUN_100091f3c(&local_278);
            bVar8 = (**(code **)(*(long *)pCVar13 + 0x18))(pCVar13,local_91c,&local_278);
            bVar8 = bVar8 ^ 1 | (byte)((uStack_274 & 4) >> 2);
            FUN_1000920c0(&local_278);
          }
          else {
            bVar8 = 1;
          }
          if (local_8b1 < '\0') {
            operator_delete(local_8c8);
          }
          if (local_8c9 < '\0') {
            operator_delete(local_8e0);
          }
          if (local_8e1 < '\0') {
            operator_delete(local_8f8);
          }
          if (local_8f9 < '\0') {
            operator_delete(local_910);
          }
        }
        iVar9 = *(int *)(param_2 + 0x10);
        _sprintf(acStack_478,"texture/avatar/%s_body_%02d_ear_b_%02d.tga");
        Model::ChangeTexture(param_1,PTR_s_ear_100f83ab8,acStack_478,0);
        iVar24 = 1;
        do {
          _sprintf(acStack_478,"ear_%02d");
          bVar1 = false;
          if (iVar9 == iVar24) {
            bVar1 = bVar8;
          }
          uVar10 = Model::SetNodeVisible(param_1,acStack_478,(bool)bVar1);
          bVar6 = iVar24 != 99;
          iVar24 = iVar24 + 1;
          uVar4 = 0;
          if (bVar6) {
            uVar4 = uVar10;
          }
        } while ((uVar4 & 1) != 0);
      }
      Model::GetMaterial((char *)param_1);
      this = (CMaterial *)CONCAT44(uStack_274,local_278);
      if ((this != (CMaterial *)0x0) &&
         (iVar24 = *(int *)this, *(int *)this = iVar24 + -1, iVar24 + -1 == 0)) {
        pvVar17 = (void *)glitch::video::CMaterial::~CMaterial(this);
        operator_delete(pvVar17);
        this = (CMaterial *)extraout_x0;
      }
      iVar9 = GetEqCapType((CAvatarModel *)this,*(uint *)(param_2 + 0x14));
      uVar14 = 0;
      iVar24 = 0;
      if (iVar9 != 2) {
        iVar24 = *(int *)(param_2 + 8);
      }
      do {
        uVar27 = uVar14;
        _sprintf(acStack_478,"hair_%02d");
        iVar23 = (int)uVar14;
        uVar10 = Model::SetNodeVisible(param_1,acStack_478,iVar9 != 0 && iVar24 == iVar23);
        uVar14 = (ulong)(iVar23 + 1);
        uVar4 = 0;
        if (iVar23 != 99) {
          uVar4 = uVar10;
        }
      } while ((uVar4 & 1) != 0);
      pCVar18 = (CAvatarModel *)
                ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x1c),6,0,3,0,0,
                               param_8,uVar27);
      uVar10 = 1;
      local_920[0] = (ItemDisplayInfo)0x1;
      pCVar18 = (CAvatarModel *)IsEqUseSkirt(pCVar18,*(uint *)(param_2 + 0x24),(bool *)local_920);
      local_921 = true;
      uVar11 = IsEqUseSkirt(pCVar18,*(uint *)(param_2 + 0x20),&local_921);
      uVar25 = (uint)pCVar18;
      uVar4 = uVar25 | uVar11;
      if (uVar4 == 1) {
        if ((uVar25 & (byte)local_920[0] & 1) == 0) {
          uVar26 = uVar11 & local_921;
          uVar10 = uVar26;
        }
        else {
          uVar26 = 1;
        }
      }
      else {
        uVar26 = 0;
      }
      uVar12 = Model::SetNodeVisible(param_1,"special_01",(bool)((byte)uVar4 & ((byte)uVar10 ^ 1)));
      uVar4 = uVar4 & (uVar12 | uVar4 ^ 1 | uVar10);
      bVar6 = (bool)((byte)uVar4 ^ 1);
      iVar24 = 1;
      do {
        _sprintf(acStack_478,"lowerleg_%02d");
        bVar7 = false;
        if (iVar24 == 1) {
          bVar7 = bVar6;
        }
        uVar14 = Model::SetNodeVisible(param_1,acStack_478,bVar7);
        iVar9 = iVar24;
        if ((uVar14 & 1) == 0) {
          if (0x13 < iVar24) break;
          iVar9 = 0x13;
          if (iVar24 < 2) {
            iVar9 = iVar24;
          }
        }
        iVar24 = iVar9 + 1;
      } while (iVar9 < 99);
      Model::SetNodeVisible(param_1,"skirt_01",SUB41(uVar26,0));
      Model::SetNodeVisible(param_1,"upperleg_01",bVar6);
      if (uVar4 == 0) {
        SetBodyImage((CAvatarModel *)param_1,8,0);
        pcVar16 = "lowerleg";
        uVar21 = 4;
LAB_1000910f8:
        ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x24),6,0,uVar21,pcVar16,0)
        ;
      }
      else {
        SetBodyImage((CAvatarModel *)param_1,4,0);
        if (uVar25 != 0) {
          pcVar16 = (char *)0x0;
          uVar21 = 8;
          goto LAB_1000910f8;
        }
      }
      if (uVar11 == 0) {
        SetBodyImage((CAvatarModel *)param_1,9,0);
        pcVar16 = (char *)0x0;
        uVar21 = 6;
      }
      else {
        SetBodyImage((CAvatarModel *)param_1,6,0);
        pcVar16 = "lowerarm";
        uVar21 = 9;
      }
      ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x20),5,0,uVar21,pcVar16,0);
      if ((uVar4 & 1) == 0) {
        SetBodyImage((CAvatarModel *)param_1,8,0);
      }
      uVar14 = 1;
      do {
        uVar27 = uVar14;
        _sprintf(acStack_478,"lowerarm_%02d");
        uVar10 = (uint)uVar14;
        uVar19 = Model::SetNodeVisible(param_1,acStack_478,uVar10 == 1);
        if ((uVar19 & 1) == 0) {
          if (0x13 < (int)uVar10) break;
          uVar11 = 0x13;
          if ((int)uVar10 < 2) {
            uVar11 = uVar10;
          }
          uVar14 = (ulong)uVar11;
        }
        iVar24 = (int)uVar14;
        uVar14 = (ulong)(iVar24 + 1);
      } while (iVar24 < 99);
      pcVar16 = (char *)0x0;
      if (uVar4 == 0) {
        pcVar16 = "lowerleg";
      }
      ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x28),7,0,7,pcVar16,0x14,
                     param_8,uVar27);
      pcVar16 = (char *)0x1;
      do {
        pcVar15 = pcVar16;
        _sprintf(acStack_478,"cape_%02d");
        iVar24 = (int)pcVar16;
        uVar10 = Model::SetNodeVisible(param_1,acStack_478,iVar24 == 1);
        pcVar16 = (char *)(ulong)(iVar24 + 1);
        uVar4 = 0;
        if (iVar24 != 99) {
          uVar4 = uVar10;
        }
      } while ((uVar4 & 1) != 0);
      if ((param_4 >> 3 & 1) != 0) {
        iVar24 = 0x14;
        do {
          pcVar15 = "lowerarm";
          _sprintf((char *)&local_278,"%s_%02d");
          uVar14 = Model::SetNodeVisible(param_1,(char *)&local_278,iVar24 == 1);
          iVar9 = iVar24;
          if ((uVar14 & 1) == 0) {
            if (0x13 < iVar24) break;
            iVar9 = 0x13;
            if (iVar24 < 2) {
              iVar9 = iVar24;
            }
          }
          iVar24 = iVar9 + 1;
        } while (iVar9 < 99);
        SetBodyImage((CAvatarModel *)param_1,0xb,0);
        ChangeExModel((CAvatarModel *)param_1,0xb,0,0,0,0);
        ChangeExModel((CAvatarModel *)param_1,0xc,0,0,0,0);
        ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x2c),8,0,5,"lowerarm",0x14
                      );
      }
      ChangeExModel((CAvatarModel *)param_1,3,0,0,0,0);
      ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x14),1,0,10,0,0,param_8,
                     pcVar15);
      SysBodyTexture((CAvatarModel *)param_1);
      *(undefined4 *)(param_2 + 0x14) = uVar2;
    }
    if ((param_4 >> 2 & 1) != 0) {
      ChangeExModel((CAvatarModel *)param_1,4,0,0,0,0);
      ChangeExModel((CAvatarModel *)param_1,5,0,0,0,0);
      ChangeEqInBody((CAvatarModel *)param_1,*(undefined4 *)(param_2 + 0x18),3,2,0,0,0);
    }
    if ((param_4 >> 4 & 1) != 0) {
      ChangeDecoration(param_1,*(undefined4 *)(param_2 + 0x4c),0xd);
      ChangeDecoration(param_1,*(undefined4 *)(param_2 + 0x50),0xe);
      ChangeDecoration(param_1,*(undefined4 *)(param_2 + 0x54),0xf);
    }
    if ((param_4 & 1) != 0) {
      if (*(int *)(param_2 + 0x40) == 0) {
        ChangeWeapon(param_1,*(undefined4 *)(param_2 + 0x34),0);
        bVar6 = *(int *)(param_2 + 0x44) != 4;
        bVar7 = *(int *)(param_2 + 0x48) != 5;
        uVar22 = 6;
        uVar2 = uVar22;
        if (bVar6 || bVar7) {
          uVar2 = 1;
        }
        ChangeWeapon(param_1,*(undefined4 *)(param_2 + 0x38),uVar2);
        if (!bVar6 && !bVar7) {
          uVar22 = 1;
        }
        ChangeExModel((CAvatarModel *)param_1,uVar22,0,0,0,0);
      }
      else {
        ChangeWeapon(param_1,*(int *)(param_2 + 0x40),0);
        ChangeExModel((CAvatarModel *)param_1,1,0,0,0,0);
        ChangeExModel((CAvatarModel *)param_1,6,0,0,0,0);
      }
    }
  }
  Model::AttachEffectToBody(param_1,aCStack_8a0);
  plVar20 = *(long **)(param_1 + 0x80);
  if (plVar20 != (long *)0x0) {
    (**(code **)(*plVar20 + 0x170))(plVar20,1);
  }
LAB_1000914cc:
  FUN_100092214(aCStack_8a0);
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_78) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== ChangeEqInBody @ 10008fa48 ====

/* WARNING: Type propagation algorithm not settling */
/* CAvatarModel::ChangeEqInBody(unsigned int, ItemPrototype::INVENTORY_TYPE,
   CAvatarModel::_TEXTURE_PART, CAvatarModel::_BODY_PART, char const*, int) */

void __thiscall
CAvatarModel::ChangeEqInBody
          (CAvatarModel *this,undefined8 param_2,int param_3,uint param_4,ulong param_5,long param_6
          ,uint param_7)

{
  char *******pppppppcVar1;
  undefined8 *******pppppppuVar2;
  undefined1 uVar3;
  undefined *puVar4;
  int iVar5;
  uint uVar6;
  CTableCache *pCVar7;
  ulong uVar8;
  void *pvVar9;
  uint uVar10;
  undefined8 uVar11;
  CMaterial *local_2f0;
  ItemDisplayInfo aIStack_2e8 [4];
  uint local_2e4;
  uint local_2e0;
  char *******local_2d8;
  long local_2d0;
  char local_2c1;
  undefined8 *******local_2c0 [2];
  char local_2a9;
  void *local_2a8;
  char local_291;
  void *local_290;
  char local_279;
  char local_268 [8];
  undefined8 *******local_260 [2];
  char local_249;
  long local_68;
  
  puVar4 = PTR_s_instance_100f7da60;
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((int)param_2 != 0) {
    pCVar7 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    ItemDisplayInfo::ItemDisplayInfo(aIStack_2e8);
    iVar5 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,param_2,aIStack_2e8);
    if (iVar5 == 0) {
LAB_10008feb4:
      uVar3 = true;
    }
    else {
      if (99 < local_2e4) {
        pCVar7 = DatabaseMgr::GetTable<ItemModelData>(*(DatabaseMgr **)puVar4);
        FUN_100091f3c(local_268);
        iVar5 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,local_2e4,local_268);
        if (iVar5 != 0) {
          if (param_3 == 1) {
            pppppppuVar2 = local_260[0];
            if (-1 < local_249) {
              pppppppuVar2 = local_260;
            }
            pppppppcVar1 = local_2d8;
            if (-1 < local_2c1) {
              pppppppcVar1 = (char *******)&local_2d8;
            }
            uVar11 = 3;
            ChangeExModel(this,3,pppppppuVar2,pppppppcVar1,0,0);
LAB_10008fdbc:
            AttachEffectToExModel(this,uVar11,local_268);
          }
          else if (param_3 == 8) {
            pppppppuVar2 = local_260[0];
            if (-1 < local_249) {
              pppppppuVar2 = local_260;
            }
            pppppppcVar1 = local_2d8;
            if (-1 < local_2c1) {
              pppppppcVar1 = (char *******)&local_2d8;
            }
            ChangeExModel(this,0xb,pppppppuVar2,pppppppcVar1,0,0);
            AttachEffectToExModel(this,0xb,local_268);
            if (local_2e0 == 0) {
              pppppppuVar2 = local_260[0];
              if (-1 < local_249) {
                pppppppuVar2 = local_260;
              }
              pppppppcVar1 = local_2d8;
              if (-1 < local_2c1) {
                pppppppcVar1 = (char *******)&local_2d8;
              }
              uVar11 = 0xc;
              ChangeExModel(this,0xc,pppppppuVar2,pppppppcVar1,1,1);
              goto LAB_10008fdbc;
            }
          }
          else if (param_3 == 3) {
            pppppppuVar2 = local_260[0];
            if (-1 < local_249) {
              pppppppuVar2 = local_260;
            }
            pppppppcVar1 = local_2d8;
            if (-1 < local_2c1) {
              pppppppcVar1 = (char *******)&local_2d8;
            }
            ChangeExModel(this,4,pppppppuVar2,pppppppcVar1,0,0);
            AttachEffectToExModel(this,4,local_268);
            if (local_2e0 == 0) {
              pppppppuVar2 = local_260[0];
              if (-1 < local_249) {
                pppppppuVar2 = local_260;
              }
              pppppppcVar1 = local_2d8;
              if (-1 < local_2c1) {
                pppppppcVar1 = (char *******)&local_2d8;
              }
              uVar11 = 5;
              ChangeExModel(this,5,pppppppuVar2,pppppppcVar1,1,0);
              goto LAB_10008fdbc;
            }
          }
        }
        if (99 < local_2e0) {
          uVar6 = (**(code **)(*(long *)pCVar7 + 0x18))(pCVar7,local_2e0,local_268);
          uVar6 = uVar6 ^ 1;
          uVar10 = uVar6;
          if (param_3 != 3) {
            uVar10 = 1;
          }
          if ((uVar10 & 1) == 0) {
            if (-1 < local_249) {
              local_260[0] = local_260;
            }
            pppppppuVar2 = local_2c0[0];
            if (-1 < local_2a9) {
              pppppppuVar2 = local_2c0;
            }
            uVar11 = 5;
            ChangeExModel(this,5,local_260[0],pppppppuVar2,0,0);
          }
          else {
            if (param_3 != 8) {
              uVar6 = 1;
            }
            if ((uVar6 & 1) != 0) goto LAB_10008feac;
            if (-1 < local_249) {
              local_260[0] = local_260;
            }
            pppppppuVar2 = local_2c0[0];
            if (-1 < local_2a9) {
              pppppppuVar2 = local_2c0;
            }
            uVar11 = 0xc;
            ChangeExModel(this,0xc,local_260[0],pppppppuVar2,0,0);
          }
          AttachEffectToExModel(this,uVar11,local_268);
        }
LAB_10008feac:
        FUN_1000920c0(local_268);
        goto LAB_10008feb4;
      }
      if ((param_6 != 0) && ((int)param_7 < 100)) {
        do {
          _sprintf(local_268,"%s_%02d");
          uVar8 = Model::SetNodeVisible((Model *)this,local_268,param_7 == local_2e4);
          uVar10 = param_7;
          if ((uVar8 & 1) == 0) {
            if (0x13 < (int)param_7) break;
            uVar10 = 0x13;
            if ((int)param_7 < 2) {
              uVar10 = param_7;
            }
          }
          param_7 = uVar10 + 1;
        } while ((int)uVar10 < 99);
      }
      if (param_4 == 0) {
        if ((int)param_5 == 5) {
          if (local_2e4 < 0x14) {
            SetBodyImage(this,0xb,0);
            param_5 = 5;
          }
          else {
            SetBodyImage(this,5,0);
            param_5 = 0xb;
          }
        }
        pppppppcVar1 = local_2d8;
        if (-1 < local_2c1) {
          pppppppcVar1 = (char *******)&local_2d8;
        }
        _strcpy(&_s_bodyImage + (param_5 & 0xffffffff) * 0x40,(char *)pppppppcVar1);
        SetBodyImage(this,param_5,&_s_bodyImage + (param_5 & 0xffffffff) * 0x40);
      }
      else {
        local_268[0] = '\0';
        if (local_2c1 < '\0') {
          if (local_2d0 != 0) goto LAB_10008fc78;
        }
        else if (local_2c1 != '\0') {
LAB_10008fc78:
          _sprintf(local_268,"texture/avatar/%s");
        }
        Model::ChangeTexture((Model *)this,(&m_avatarTextureMaterialUID)[param_4],local_268,0);
        Model::GetMaterial((char *)this);
        if ((local_2f0 != (CMaterial *)0x0) &&
           (iVar5 = *(int *)local_2f0, *(int *)local_2f0 = iVar5 + -1, iVar5 + -1 == 0)) {
          pvVar9 = (void *)glitch::video::CMaterial::~CMaterial(local_2f0);
          operator_delete(pvVar9);
        }
      }
      uVar3 = false;
    }
    if (local_279 < '\0') {
      operator_delete(local_290);
    }
    if (local_291 < '\0') {
      operator_delete(local_2a8);
    }
    if (local_2a9 < '\0') {
      operator_delete(local_2c0[0]);
    }
    if (local_2c1 < '\0') {
      operator_delete(local_2d8);
    }
    if (!(bool)uVar3) goto LAB_10008ffa8;
  }
  if ((param_4 == 0) && (SetBodyImage(this,param_5,0), (int)param_5 == 5)) {
    SetBodyImage(this,0xb,0);
  }
LAB_10008ffa8:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== GetEqCapType @ 10008effc ====

/* WARNING: Removing unreachable block (ram,0x00010008f118) */
/* WARNING: Removing unreachable block (ram,0x00010008f108) */
/* WARNING: Removing unreachable block (ram,0x00010008f0f8) */
/* WARNING: Removing unreachable block (ram,0x00010008f128) */
/* WARNING: Removing unreachable block (ram,0x00010008f134) */
/* CAvatarModel::GetEqCapType(unsigned int) */

uint __thiscall CAvatarModel::GetEqCapType(CAvatarModel *this,uint param_1)

{
  uint uVar1;
  undefined *puVar2;
  uint uVar3;
  int iVar4;
  CTableCache *pCVar5;
  undefined1 auStack_1f0 [4];
  uint local_1ec;
  ItemDisplayInfo aIStack_b0 [4];
  uint local_ac;
  
  puVar2 = PTR_s_instance_100f7da60;
  if (param_1 == 0) {
    return 1;
  }
  pCVar5 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
  ItemDisplayInfo::ItemDisplayInfo(aIStack_b0);
  uVar3 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,param_1,aIStack_b0);
  uVar1 = 0;
  if (99 < local_ac) {
    uVar1 = uVar3;
  }
  if (uVar1 != 1) goto LAB_10008f0b8;
  pCVar5 = DatabaseMgr::GetTable<ItemModelData>(*(DatabaseMgr **)puVar2);
  FUN_100091f3c(auStack_1f0);
  iVar4 = (**(code **)(*(long *)pCVar5 + 0x18))(pCVar5,local_ac,auStack_1f0);
  if (iVar4 == 0) {
LAB_10008f09c:
    param_1 = 0;
  }
  else if ((local_1ec & 1) == 0) {
    if ((local_1ec >> 1 & 1) == 0) goto LAB_10008f09c;
    param_1 = 2;
  }
  else {
    param_1 = 1;
  }
  FUN_1000920c0(auStack_1f0);
LAB_10008f0b8:
  if ((uVar1 & 1) == 0) {
    return 1;
  }
  return param_1;
}



// ==== IsEqUseSkirt @ 10008f164 ====

/* CAvatarModel::IsEqUseSkirt(unsigned int, bool&) */

undefined8 __thiscall CAvatarModel::IsEqUseSkirt(CAvatarModel *this,uint param_1,bool *param_2)

{
  int iVar1;
  CTableCache *pCVar2;
  undefined8 uVar3;
  ItemDisplayInfo aIStack_b0 [8];
  uint local_a8;
  void *local_a0;
  char local_89;
  void *local_88;
  char local_71;
  void *local_70;
  char local_59;
  void *local_58;
  char local_41;
  
  if (param_1 == 0) {
    uVar3 = 0;
  }
  else {
    pCVar2 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    ItemDisplayInfo::ItemDisplayInfo(aIStack_b0);
    iVar1 = (**(code **)(*(long *)pCVar2 + 0x18))(pCVar2,param_1,aIStack_b0);
    if ((iVar1 == 0) || ((local_a8 & 0xfffffffe) != 0x62)) {
      if (local_41 < '\0') {
        operator_delete(local_58);
      }
      if (local_59 < '\0') {
        operator_delete(local_70);
      }
      if (local_71 < '\0') {
        operator_delete(local_88);
      }
      uVar3 = 0;
    }
    else {
      *param_2 = local_a8 == 99;
      if (local_41 < '\0') {
        operator_delete(local_58);
      }
      if (local_59 < '\0') {
        operator_delete(local_70);
      }
      if (local_71 < '\0') {
        operator_delete(local_88);
      }
      uVar3 = 1;
    }
    if (local_89 < '\0') {
      operator_delete(local_a0);
    }
  }
  return uVar3;
}



