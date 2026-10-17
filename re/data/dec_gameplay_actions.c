// ==== ChangeDecoration @ 100090020 ====

/* WARNING: Type propagation algorithm not settling */
/* CAvatarModel::ChangeDecoration(unsigned int, CAvatarModel::_MODEL_EX_INDEX, float) */

void CAvatarModel::ChangeDecoration(CAvatarModel *param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 *******pppppppuVar1;
  undefined *puVar2;
  int iVar3;
  CTableCache *pCVar4;
  undefined1 auStack_470 [8];
  undefined8 *******local_468 [2];
  char local_451;
  ItemDisplayInfo aIStack_330 [4];
  int local_32c;
  undefined8 *******local_320 [2];
  char local_309;
  void *local_308;
  char local_2f1;
  void *local_2f0;
  char local_2d9;
  void *local_2d8;
  char local_2c1;
  int local_2b0 [98];
  void *local_128;
  char local_111;
  void *local_100;
  char local_e9;
  void *local_c0;
  char local_a9;
  void *local_98;
  char local_81;
  void *local_80;
  
  ChangeExModel(param_1,param_3,0,0,0,0);
  puVar2 = PTR_s_instance_100f7da60;
  if (((int)param_2 != 0) && (0xfffffffc < (int)param_3 - 0x10U)) {
    pCVar4 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
    ItemPrototype::ItemPrototype((ItemPrototype *)local_2b0);
    (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,param_2,local_2b0);
    if (local_2b0[0] != 0) {
      pCVar4 = DatabaseMgr::GetTable<ItemDisplayInfo>(*(DatabaseMgr **)puVar2);
      ItemDisplayInfo::ItemDisplayInfo(aIStack_330);
      iVar3 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_2b0[0],aIStack_330);
      if ((iVar3 != 0) && (local_32c != 0)) {
        pCVar4 = DatabaseMgr::GetTable<ItemModelData>(*(DatabaseMgr **)puVar2);
        FUN_100091f3c(auStack_470);
        iVar3 = (**(code **)(*(long *)pCVar4 + 0x18))(pCVar4,local_32c,auStack_470);
        if (iVar3 != 0) {
          if (-1 < local_451) {
            local_468[0] = local_468;
          }
          pppppppuVar1 = local_320[0];
          if (-1 < local_309) {
            pppppppuVar1 = local_320;
          }
          ChangeExModel(param_1,param_3,local_468[0],pppppppuVar1,0,0);
          AttachEffectToExModel(param_1,param_3,auStack_470);
        }
        FUN_1000920c0(auStack_470);
      }
      if (local_2c1 < '\0') {
        operator_delete(local_2d8);
      }
      if (local_2d9 < '\0') {
        operator_delete(local_2f0);
      }
      if (local_2f1 < '\0') {
        operator_delete(local_308);
      }
      if (local_309 < '\0') {
        operator_delete(local_320[0]);
      }
    }
    if (local_80 != (void *)0x0) {
      operator_delete(local_80);
    }
    if (local_81 < '\0') {
      operator_delete(local_98);
    }
    if (local_a9 < '\0') {
      operator_delete(local_c0);
    }
    if (local_e9 < '\0') {
      operator_delete(local_100);
    }
    if (local_111 < '\0') {
      operator_delete(local_128);
    }
  }
  return;
}



// ==== CastSpell @ 10010f0bc ====

/* Hero::CastSpell(unsigned int, unsigned long long) */

void __thiscall Hero::CastSpell(Hero *this,uint param_1,ulonglong param_2)

{
  undefined *puVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  Unit *pUVar5;
  undefined8 uVar6;
  char *pcVar7;
  long lVar8;
  long *plVar9;
  CGameSession *this_00;
  uint *puVar10;
  undefined8 local_50;
  undefined4 local_48;
  
  if (param_1 == 4) {
    pUVar5 = (Unit *)_GetNextCombatSwitchTarget(this,60.0);
    if (pUVar5 != (Unit *)0x0) {
      lVar8 = Unit::GetTarget((Unit *)this);
      if ((lVar8 != 0) && (((**(uint **)(lVar8 + 0x18) ^ 0xffffffff) & 0x12) != 0)) {
        (**(code **)(*(long *)this + 0x268))(this,lVar8);
      }
      (**(code **)(*(long *)this + 0x200))(this,pUVar5);
      if (((**(uint **)(pUVar5 + 0x18) ^ 0xffffffff) & 0x12) != 0) {
        CGameSession::SendChangeTarget(*(CGameSession **)PTR_s_instance_100f7da70,pUVar5);
        return;
      }
    }
  }
  else {
    if (param_1 == 9) {
      SwitchFriendlyTargetFromInput(this);
      return;
    }
    uVar6 = CanCast(this,param_1,false);
    uVar4 = (uint)uVar6;
    RuntimeSample::ObserveCastError(param_1,uVar4);
    if ((uVar4 & 0xffff) == 0x8000) {
      for (plVar9 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar9 != (long *)0x0;
          plVar9 = (long *)plVar9[1]) {
        while (param_1 < *(uint *)(plVar9 + 4)) {
          plVar9 = (long *)*plVar9;
          if (plVar9 == (long *)0x0) goto LAB_10010f2c4;
        }
        if (param_1 <= *(uint *)(plVar9 + 4)) {
          if (plVar9 != (long *)(*(long *)(this + 0x87b8) + 8)) {
            puVar10 = (uint *)plVar9[5];
            goto LAB_10010f2c8;
          }
          break;
        }
      }
LAB_10010f2c4:
      puVar10 = (uint *)0x0;
LAB_10010f2c8:
      uVar4 = puVar10[0x36];
      if ((uVar4 >> 3 & 1) != 0) {
        CastSpellToItem(this,param_1,(Item *)0x0);
        return;
      }
      if ((((byte)puVar10[0x21] >> 3 & 1) != 0) || ((puVar10[0x29] & 0xfffffffd) != 0)) {
        *(undefined4 *)(this + 0x7f08) = 0;
        *(undefined8 *)(this + 0x7f10) = 0;
        *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
        uVar4 = puVar10[0x36];
      }
      if ((uVar4 >> 0x13 & 1) == 0) {
        bVar2 = false;
      }
      else {
        lVar8 = BuffDataList::getItemDataBySpellId(*(BuffDataList **)(this + 0x5e8),*puVar10);
        bVar2 = lVar8 != 0;
      }
      if (param_2 == 0) {
        lVar8 = Unit::GetTarget((Unit *)this);
        if (lVar8 == 0) {
          param_2 = 0;
        }
        else {
          param_2 = *(ulonglong *)(lVar8 + 8);
        }
      }
      _printf("Class %u Cast Spell %u\n");
      uVar4 = 0;
      if (*(long *)(this + 0xa8) != 0) {
        uVar4 = *(uint *)(*(long *)(this + 0xa8) + 0x38);
      }
      if ((uVar4 != param_1 && !bVar2) && (this[0x94] == (Hero)0x1)) {
        (**(code **)(*(long *)this + 0xb8))(this,1);
      }
      puVar1 = PTR_s_instance_100f7da70;
      CGameSession::SendSpellCast(*(CGameSession **)PTR_s_instance_100f7da70,param_1,param_2);
      iVar3 = (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x310) + 0xa0))();
      if (iVar3 != 0) {
        this_00 = *(CGameSession **)puVar1;
        lVar8 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        CGameSession::SendRequestPlayerAttribute(this_00,*(ulonglong *)(lVar8 + 8));
      }
      if (((byte)puVar10[0x21] >> 3 & 1) == 0) {
        if (bVar2) {
          return;
        }
      }
      else {
        uVar4 = (**(code **)(*(long *)this + 0x250))(this);
        if ((uVar4 & 1) != 0 || bVar2) {
          return;
        }
      }
      local_50 = 0;
      local_48 = 0;
      SpellEffectMgr::AddSpellEffect
                (*(SpellEffectMgr **)PTR_s_instance_100f7db08,*(undefined8 *)(this + 8),
                 puVar10[0x25],0,&local_50);
    }
    else {
      if (uVar4 == 0x800a) {
        *(undefined4 *)(this + 0x7f08) = 0;
        *(undefined8 *)(this + 0x7f10) = 0;
        *(undefined4 *)(this + 0x7f1c) = 0xffffffff;
        (**(code **)(*(long *)this + 0x58))(0,this);
        StartAutoInteractive(this,*(ulonglong *)(this + 0x508),param_1);
        return;
      }
      pcVar7 = (char *)GetErrorMessage(uVar6);
      ReportError(pcVar7,0);
      if (((param_1 != 0x17) && (param_1 != 0x39)) && (param_1 != 0x71e)) {
        SfxUI::Play2DSfx(4,0,0);
        return;
      }
    }
  }
  return;
}



// ==== UpdateItem @ 1002b7fe0 ====

/* DlgShortcutBar::UpdateItem() */

void __thiscall DlgShortcutBar::UpdateItem(DlgShortcutBar *this)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  Hero *this_00;
  uint *puVar4;
  undefined8 uVar5;
  undefined8 in_x6;
  undefined8 in_x7;
  long lVar6;
  long lVar7;
  ItemStorage *this_01;
  long lVar8;
  long lVar9;
  char local_f0 [128];
  long local_70;
  
  puVar3 = PTR_s_instance_100f7dbe0;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  this_00 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Hero *)0x0) {
    lVar8 = 0;
    lVar7 = 0;
    lVar9 = -0x240;
    do {
      puVar4 = (uint *)Hero::GetShortcutBySlot(this_00,(uint)lVar7);
      if (puVar4 == (uint *)0x0) {
        lVar6 = *(long *)(this + 0x670);
        *(undefined8 *)(lVar6 + lVar9 + 0x248) = 0;
        *(undefined4 *)(lVar6 + lVar9 + 0x240) = 0;
LAB_1002b816c:
        lVar6 = *(long *)(this + 0x658) + lVar7 * 0x58;
LAB_1002b8174:
        BaseMenu::SetSWFText(*(BaseMenu **)(lVar6 + 0x40),*(undefined8 *)(lVar6 + 0x10),"",0,0,0);
        if (*(long *)(lVar6 + 0x18) != 0) {
          *(undefined1 *)(*(long *)(lVar6 + 0x18) + 0x103) = 0;
        }
      }
      else {
        uVar1 = *puVar4;
        lVar6 = *(long *)(this + 0x670);
        *(ulong *)(lVar6 + lVar9 + 0x248) = (ulong)uVar1;
        uVar2 = puVar4[1];
        *(uint *)(lVar6 + lVar9 + 0x240) = (uint)((char)uVar2 == '\0');
        if (uVar1 == 0 || (char)uVar2 == '\0') goto LAB_1002b816c;
        lVar6 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
        this_01 = *(ItemStorage **)(lVar6 + 0x8900);
        lVar6 = ItemStorage::GetItemById(this_01,*(uint *)(*(long *)(this + 0x670) + lVar9 + 0x248))
        ;
        if (lVar6 == 0) {
LAB_1002b8150:
          *(undefined8 *)(*(long *)(this + 0x670) + lVar9 + 0x248) = 0;
          tag_Goods::SetCooldown((tag_Goods *)(*(long *)(this + 0x658) + lVar8),0);
          goto LAB_1002b816c;
        }
        uVar5 = ItemStorage::GetItemCount(this_01,*(uint *)(lVar6 + 0x24),false);
        if ((int)uVar5 == 0) goto LAB_1002b8150;
        lVar6 = *(long *)(this + 0x658) + lVar8;
        if ((int)uVar5 == 1) goto LAB_1002b8174;
        local_f0[0x68] = '\0';
        local_f0[0x69] = '\0';
        local_f0[0x6a] = '\0';
        local_f0[0x6b] = '\0';
        local_f0[0x6c] = '\0';
        local_f0[0x6d] = '\0';
        local_f0[0x6e] = '\0';
        local_f0[0x6f] = '\0';
        local_f0[0x60] = '\0';
        local_f0[0x61] = '\0';
        local_f0[0x62] = '\0';
        local_f0[99] = '\0';
        local_f0[100] = '\0';
        local_f0[0x65] = '\0';
        local_f0[0x66] = '\0';
        local_f0[0x67] = '\0';
        local_f0[0x78] = '\0';
        local_f0[0x79] = '\0';
        local_f0[0x7a] = '\0';
        local_f0[0x7b] = '\0';
        local_f0[0x7c] = '\0';
        local_f0[0x7d] = '\0';
        local_f0[0x7e] = '\0';
        local_f0[0x7f] = '\0';
        local_f0[0x70] = '\0';
        local_f0[0x71] = '\0';
        local_f0[0x72] = '\0';
        local_f0[0x73] = '\0';
        local_f0[0x74] = '\0';
        local_f0[0x75] = '\0';
        local_f0[0x76] = '\0';
        local_f0[0x77] = '\0';
        local_f0[0x48] = '\0';
        local_f0[0x49] = '\0';
        local_f0[0x4a] = '\0';
        local_f0[0x4b] = '\0';
        local_f0[0x4c] = '\0';
        local_f0[0x4d] = '\0';
        local_f0[0x4e] = '\0';
        local_f0[0x4f] = '\0';
        local_f0[0x40] = '\0';
        local_f0[0x41] = '\0';
        local_f0[0x42] = '\0';
        local_f0[0x43] = '\0';
        local_f0[0x44] = '\0';
        local_f0[0x45] = '\0';
        local_f0[0x46] = '\0';
        local_f0[0x47] = '\0';
        local_f0[0x58] = '\0';
        local_f0[0x59] = '\0';
        local_f0[0x5a] = '\0';
        local_f0[0x5b] = '\0';
        local_f0[0x5c] = '\0';
        local_f0[0x5d] = '\0';
        local_f0[0x5e] = '\0';
        local_f0[0x5f] = '\0';
        local_f0[0x50] = '\0';
        local_f0[0x51] = '\0';
        local_f0[0x52] = '\0';
        local_f0[0x53] = '\0';
        local_f0[0x54] = '\0';
        local_f0[0x55] = '\0';
        local_f0[0x56] = '\0';
        local_f0[0x57] = '\0';
        local_f0[0x28] = '\0';
        local_f0[0x29] = '\0';
        local_f0[0x2a] = '\0';
        local_f0[0x2b] = '\0';
        local_f0[0x2c] = '\0';
        local_f0[0x2d] = '\0';
        local_f0[0x2e] = '\0';
        local_f0[0x2f] = '\0';
        local_f0[0x20] = '\0';
        local_f0[0x21] = '\0';
        local_f0[0x22] = '\0';
        local_f0[0x23] = '\0';
        local_f0[0x24] = '\0';
        local_f0[0x25] = '\0';
        local_f0[0x26] = '\0';
        local_f0[0x27] = '\0';
        local_f0[0x38] = '\0';
        local_f0[0x39] = '\0';
        local_f0[0x3a] = '\0';
        local_f0[0x3b] = '\0';
        local_f0[0x3c] = '\0';
        local_f0[0x3d] = '\0';
        local_f0[0x3e] = '\0';
        local_f0[0x3f] = '\0';
        local_f0[0x30] = '\0';
        local_f0[0x31] = '\0';
        local_f0[0x32] = '\0';
        local_f0[0x33] = '\0';
        local_f0[0x34] = '\0';
        local_f0[0x35] = '\0';
        local_f0[0x36] = '\0';
        local_f0[0x37] = '\0';
        local_f0[8] = '\0';
        local_f0[9] = '\0';
        local_f0[10] = '\0';
        local_f0[0xb] = '\0';
        local_f0[0xc] = '\0';
        local_f0[0xd] = '\0';
        local_f0[0xe] = '\0';
        local_f0[0xf] = '\0';
        local_f0[0] = '\0';
        local_f0[1] = '\0';
        local_f0[2] = '\0';
        local_f0[3] = '\0';
        local_f0[4] = '\0';
        local_f0[5] = '\0';
        local_f0[6] = '\0';
        local_f0[7] = '\0';
        local_f0[0x18] = '\0';
        local_f0[0x19] = '\0';
        local_f0[0x1a] = '\0';
        local_f0[0x1b] = '\0';
        local_f0[0x1c] = '\0';
        local_f0[0x1d] = '\0';
        local_f0[0x1e] = '\0';
        local_f0[0x1f] = '\0';
        local_f0[0x10] = '\0';
        local_f0[0x11] = '\0';
        local_f0[0x12] = '\0';
        local_f0[0x13] = '\0';
        local_f0[0x14] = '\0';
        local_f0[0x15] = '\0';
        local_f0[0x16] = '\0';
        local_f0[0x17] = '\0';
        _snprintf(local_f0,0x80,"%u");
        BaseMenu::SetSWFText
                  (*(BaseMenu **)(lVar6 + 0x40),*(undefined8 *)(lVar6 + 0x10),local_f0,0,0,0,in_x6,
                   in_x7,uVar5);
        if (*(long *)(lVar6 + 0x18) != 0) {
          *(undefined1 *)(*(long *)(lVar6 + 0x18) + 0x103) = 1;
        }
      }
      lVar7 = lVar7 + 1;
      lVar8 = lVar8 + 0x58;
      lVar9 = lVar9 + 0x10;
    } while (lVar9 != 0);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



// ==== SendSetActionBar @ 100069028 ====

/* WARNING: Removing unreachable block (ram,0x0001000690bc) */
/* WARNING: Removing unreachable block (ram,0x00010006910c) */
/* CGameSession::SendSetActionBar(unsigned int, unsigned int, unsigned int, unsigned int) */

void __thiscall
CGameSession::SendSetActionBar
          (CGameSession *this,uint param_1,uint param_2,uint param_3,uint param_4)

{
  undefined **local_190;
  undefined8 local_188;
  uint *local_180;
  undefined8 local_178;
  undefined8 local_170;
  undefined8 uStack_168;
  undefined2 local_160;
  uint local_15c;
  uint uStack_158;
  uint uStack_154;
  uint uStack_150;
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_160 = 0x242;
  local_178 = 0;
  local_188 = 0x100;
  local_190 = &PTR_FUN_100e709f8;
  uStack_168 = 0x10;
  local_170 = 0x10;
  local_180 = &local_15c;
  local_15c = param_1;
  uStack_158 = param_2;
  uStack_154 = param_3;
  uStack_150 = param_4;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_190);
  local_190 = &PTR_FUN_100e709f8;
  if ((local_180 != (uint *)0x0) && (local_180 != &local_15c)) {
    operator_delete__(local_180);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}



// ==== CastTargetEnemy @ 1000f97a0 ====

/* SpellCastTarget::CastTargetEnemy(Unit*) */

undefined4 __thiscall SpellCastTarget::CastTargetEnemy(SpellCastTarget *this,Unit *param_1)

{
  int iVar1;
  long *plVar2;
  undefined4 uVar3;
  
  if (*(ulonglong *)this == 0) {
    uVar3 = 0x800e;
  }
  else {
    plVar2 = (long *)ObjectServer::GetUnit
                               (*(ObjectServer **)PTR_s_instance_100f7daa0,*(ulonglong *)this);
    if ((plVar2 == (long *)0x0) ||
       (iVar1 = (**(code **)(*(long *)param_1 + 0x140))(param_1,plVar2), iVar1 == 0)) {
      uVar3 = 0x8002;
    }
    else {
      iVar1 = (**(code **)(*plVar2 + 0x240))(plVar2);
      uVar3 = 0x8004;
      if (iVar1 == 0) {
        uVar3 = 0x8000;
      }
    }
  }
  return uVar3;
}



