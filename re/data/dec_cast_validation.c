// ==== CanCast @ 10011477c ====

/* WARNING: Type propagation algorithm not settling */
/* Hero::CanCast(unsigned int, bool) */

int __thiscall Hero::CanCast(Hero *this,uint param_1,bool param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  ulong uVar5;
  long lVar6;
  CTableCache *pCVar7;
  LocatableObject *pLVar8;
  Unit *pUVar9;
  long *plVar10;
  uint *puVar11;
  Item *this_00;
  int *piVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  SpellCastTarget aSStack_68 [24];
  
  if ((param_1 == 4) || (param_1 == 9)) {
    return 0x8000;
  }
  if (0 < *(int *)(this + 0x5c4)) {
    return 0x8008;
  }
  uVar5 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar5 & 1) != 0) {
    return 0x800d;
  }
  for (plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8); plVar10 != (long *)0x0;
      plVar10 = (long *)*plVar10) {
    while (*(uint *)(plVar10 + 4) <= param_1) {
      if (param_1 <= *(uint *)(plVar10 + 4)) {
        if ((plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) ||
           (piVar12 = (int *)plVar10[5], piVar12 == (int *)0x0)) goto LAB_100114840;
        goto LAB_100114898;
      }
      plVar10 = (long *)plVar10[1];
      if (plVar10 == (long *)0x0) goto LAB_100114840;
    }
  }
LAB_100114840:
  LoadSpellProto(this,param_1);
  plVar10 = *(long **)(*(long *)(this + 0x87b8) + 8);
  if (plVar10 == (long *)0x0) {
    return 0x8005;
  }
  do {
    if (param_1 < *(uint *)(plVar10 + 4)) {
      plVar10 = (long *)*plVar10;
    }
    else {
      if (param_1 <= *(uint *)(plVar10 + 4)) {
        if (plVar10 == (long *)(*(long *)(this + 0x87b8) + 8)) {
          return 0x8005;
        }
        piVar12 = (int *)plVar10[5];
        if (piVar12 == (int *)0x0) {
          return 0x8005;
        }
LAB_100114898:
        lVar6 = *(long *)(this + 0x89e8);
        if (lVar6 == 0) {
          pCVar7 = DatabaseMgr::GetTable<MapInfo>(*(DatabaseMgr **)PTR_s_instance_100f7da60);
          lVar6 = (**(code **)(*(long *)pCVar7 + 0x38))(pCVar7,*(undefined4 *)(this + 0x1c4));
          *(long *)(this + 0x89e8) = lVar6;
          if (lVar6 != 0) goto LAB_1001148c8;
        }
        else {
LAB_1001148c8:
          if (((uint)piVar12[0x24] >> (ulong)(*(int *)(lVar6 + 8) - 1U & 0x1f) & 1) != 0) {
            return 0x8013;
          }
        }
        if (((piVar12[0x36] & 0x80010U) == 0x10) &&
           (uVar5 = (**(code **)(*(long *)this + 0x1a0))(this), (uVar5 & 1) != 0)) {
          return 0x8015;
        }
        pLVar8 = (LocatableObject *)Unit::GetTarget((Unit *)this);
        if (pLVar8 == (LocatableObject *)0x0) {
LAB_100114990:
          SpellCastTarget::SpellCastTarget(aSStack_68);
          iVar2 = SpellCastTarget::CheckCastTarget(aSStack_68,this,piVar12[0x29]);
          if (iVar2 == 0x8000) {
            pLVar8 = (LocatableObject *)0x0;
          }
          else {
            uVar4 = piVar12[0x29];
            if (((uVar4 < 8) && ((1 << (ulong)(uVar4 & 0x1f) & 0xa8U) != 0)) || (param_2)) {
              return 0x800e;
            }
            fVar13 = (float)(**(code **)(*(long *)this + 0x178))(this);
            pUVar9 = (Unit *)GetNearestTarget(this,fVar13,uVar4 != 6,uVar4 == 6);
            if (pUVar9 == (Unit *)0x0) {
              return 0x800e;
            }
            TargetEnemy(this,pUVar9);
            pLVar8 = (LocatableObject *)Unit::GetTarget((Unit *)this);
            if (pLVar8 == (LocatableObject *)0x0) {
              return 0x800e;
            }
          }
        }
        else {
          if ((((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 0x12) != 0) &&
               ((uVar4 = piVar12[0x29], 9 < uVar4 || ((1 << (ulong)(uVar4 & 0x1f) & 0x205U) == 0))))
              && ((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) != 0 ||
                  ((iVar2 = (**(code **)(*(long *)this + 0x148))(this,pLVar8), iVar2 == 0 ||
                   (uVar4 != 4)))))) &&
             (uVar5 = Unit::IsBlockedFromTarget((Unit *)this,pLVar8,1.5), (uVar5 & 1) != 0)) {
            return 0x800a;
          }
          if (((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 0x12) == 0) && (piVar12[0x29] != 0)) &&
             (lVar6 = ObjectMgr::GetStaticObject
                                (*(ObjectMgr **)PTR_s_instance_100f7dbe0,
                                 *(ulonglong *)(this + 0x508)), param_1 != *(uint *)(lVar6 + 0x650))
             ) goto LAB_100114990;
        }
        uVar4 = piVar12[0x17];
        if ((uVar4 == 0xffffffff) || ((*(byte *)(piVar12 + 0x36) >> 3 & 1) != 0))
        goto LAB_100114b10;
        if ((uVar4 < 0x1d1) &&
           ((this_00 = *(Item **)(*(long *)(this + 0x8900) + (ulong)uVar4 * 8 + 0x70),
            this_00 != (Item *)0x0 && (lVar6 = Item::GetProto(this_00), lVar6 != 0)))) {
          iVar2 = piVar12[0x18];
          uVar4 = piVar12[0x19];
          if (iVar2 == 0) {
            if (uVar4 != 0) {
              bVar1 = false;
              goto LAB_100114adc;
            }
          }
          else {
            lVar6 = Item::GetProto(this_00);
            bVar1 = iVar2 != *(int *)(lVar6 + 4);
            if (uVar4 == 0) {
              if (bVar1) goto LAB_100114af4;
            }
            else {
LAB_100114adc:
              lVar6 = Item::GetProto(this_00);
              if (((uVar4 >> (ulong)(*(uint *)(lVar6 + 8) & 0x1f) & 1) == 0) || (bVar1))
              goto LAB_100114af4;
            }
          }
        }
        else {
LAB_100114af4:
          if (piVar12[0x17] - 0xdU < 3) {
            return piVar12[0x17] + 0x8009;
          }
        }
LAB_100114b10:
        if (pLVar8 != (LocatableObject *)0x0) {
          if (((((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) == 0) &&
              (uVar5 = (**(code **)(*(long *)pLVar8 + 0x240))(pLVar8), (uVar5 & 1) == 0)) &&
             ((4 < (uint)piVar12[0x29] || ((1 << (ulong)(piVar12[0x29] & 0x1f) & 0x15U) == 0)))) {
            fVar13 = (float)LocatableObject::GetDistanceFrom((LocatableObject *)this,pLVar8);
            fVar14 = (float)(**(code **)(*(long *)this + 0x178))(this);
            puVar11 = *(uint **)(pLVar8 + 0x18);
            if (((*puVar11 ^ 0xffffffff) & 0x40a) == 0) {
              fVar15 = fVar14 + (float)puVar11[0x33] * (float)puVar11[0x32];
            }
            else {
              fVar15 = fVar14 + 1.0;
              if (((*puVar11 ^ 0xffffffff) & 0x20a) != 0) {
                fVar15 = fVar14;
              }
            }
            fVar14 = (float)piVar12[0x20];
            if ((float)piVar12[0x20] <= fVar15) {
              fVar14 = fVar15;
            }
            if ((fVar14 < fVar13) || (fVar13 < (float)piVar12[0x1f])) {
              return 0x800a;
            }
          }
          if (((**(uint **)(pLVar8 + 0x18) ^ 0xffffffff) & 10) == 0) {
            uVar3 = (**(code **)(*(long *)pLVar8 + 0x240))(pLVar8);
            uVar4 = (**(code **)(*(long *)this + 0x148))(this,pLVar8);
            iVar2 = piVar12[0x29];
            if (iVar2 != 6) {
              if (iVar2 == 5) {
                if (((uVar4 | uVar3 ^ 0xffffffff) & 1) != 0) {
                  return 0x8002;
                }
                goto LAB_100114be0;
              }
              if (iVar2 != 1) goto LAB_100114be0;
              uVar4 = uVar4 ^ 0xffffffff;
            }
            iVar2 = 0x8004;
            if (uVar3 == 0) {
              iVar2 = 0x8002;
            }
            if (((uVar3 | uVar4) & 1) != 0) {
              return iVar2;
            }
          }
        }
LAB_100114be0:
        if ((piVar12[1] == 0x65) &&
           (((EntityHouse::CurrentHeroHouse != 0 &&
             ((*(uint *)(EntityHouse::CurrentHeroHouse + 0xa4) & 0xfffffffe) == 2)) ||
            ((iVar2 = (**(code **)(*(long *)this + 0x128))(), iVar2 != 0 &&
             (((iVar2 = *piVar12, iVar2 != 0x316b && (iVar2 != 0x31e1)) && (iVar2 != 0x317b))))))))
        {
          return 0x8005;
        }
        if ((*(byte *)(piVar12 + 0x21) >> 3 & 1) == 0) {
          uVar4 = piVar12[0x36];
        }
        else {
          iVar2 = (**(code **)(*(long *)this + 0x250))();
          uVar4 = piVar12[0x36];
          if ((iVar2 != 0) && ((uVar4 >> 0x13 & 1) == 0)) {
            return 0x8006;
          }
        }
        if (((uVar4 >> 0x14 & 1) != 0) &&
           ((this[0x94] != (Hero)0x1 || (*(int *)(*(long *)(this + 0xa8) + 0x38) != *piVar12)))) {
          return 0x8016;
        }
        if (piVar12[0x29] == 10 && pLVar8 == (LocatableObject *)0x0) {
          return 0x800e;
        }
        return 0x8000;
      }
      plVar10 = (long *)plVar10[1];
    }
    if (plVar10 == (long *)0x0) {
      return 0x8005;
    }
  } while( true );
}



// ==== SetItem @ 1002bbff0 ====

/* DlgShortcutBar::SetItem(unsigned long long, int, int, int) */

undefined8 __thiscall
DlgShortcutBar::SetItem(DlgShortcutBar *this,ulonglong param_1,int param_2,int param_3,int param_4)

{
  bool bVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  long lVar5;
  Hero *pHVar6;
  uint uVar7;
  long lVar8;
  ulonglong uVar9;
  ulonglong *puVar10;
  uint uVar11;
  ulong uVar12;
  long lVar13;
  long lVar14;
  ushort uVar15;
  undefined8 uVar16;
  int iVar18;
  undefined1 auVar17 [16];
  undefined8 uVar19;
  float fVar20;
  float local_90;
  uint local_78;
  byte local_74;
  ushort local_72;
  
  lVar8 = 0;
  uVar12 = 0;
  puVar10 = (ulonglong *)(*(long *)(this + 0x670) + 8);
  while ((*puVar10 != param_1 || ((int)puVar10[-1] != param_4))) {
    uVar12 = uVar12 + 1;
    lVar8 = lVar8 + -0x58;
    puVar10 = puVar10 + 2;
    if (uVar12 == 0x24) {
      uVar12 = 0;
      bVar1 = true;
LAB_1002bc0b0:
      lVar14 = 0;
      lVar13 = 0;
      lVar8 = 0;
      auVar17._0_8_ = CONCAT44(param_3,param_2);
      auVar17._8_8_ = auVar17._0_8_;
      uVar19 = NEON_fmov(0x41a00000,4);
      auVar17 = NEON_ext(auVar17,auVar17,8,1);
      do {
        if (*(character **)(*(long *)(this + 0x658) + lVar14) != (character *)0x0) {
          lVar5 = gameswf::character::get_world_matrix
                            (*(character **)(*(long *)(this + 0x658) + lVar14));
          uVar16 = *(undefined8 *)(lVar5 + 8);
          lVar5 = gameswf::character::get_world_matrix
                            (*(character **)(*(long *)(this + 0x658) + lVar14));
          local_90 = (float)uVar16;
          fVar20 = (float)((ulong)uVar19 >> 0x20);
          iVar4 = (int)(local_90 / (float)uVar19 + 0.5);
          iVar18 = (int)(*(float *)(lVar5 + 0x14) / fVar20 + 0.5);
          uVar15 = NEON_uminv(CONCAT26(-(ushort)(auVar17._4_4_ <=
                                                (int)((*(float *)(this + 0x600) -
                                                      *(float *)(this + 0x5fc)) / fVar20 + 0.5) +
                                                iVar18),
                                       CONCAT24(-(ushort)(auVar17._0_4_ <=
                                                         (int)((*(float *)(this + 0x5f8) -
                                                               *(float *)(this + 0x5f4)) /
                                                               (float)uVar19 + 0.5) + iVar4),
                                                CONCAT22(-(ushort)(iVar18 <= param_3),
                                                         -(ushort)(iVar4 <= param_2)))),2);
          if ((uVar15 & 1) != 0) {
            lVar14 = *(long *)(*(long *)(this + 0x658) + lVar14 + 8);
            if (lVar14 != 0) {
              *(undefined1 *)(lVar14 + 0x103) = 0;
            }
            *(undefined8 *)(this + 0x298) = 0;
            uVar9 = *(ulonglong *)((int *)(*(long *)(this + 0x670) + lVar13) + 2);
            if (((uVar9 != 0) && (iVar4 = *(int *)(*(long *)(this + 0x670) + lVar13), iVar4 != 0))
               && (uVar9 != param_1 || iVar4 != param_4)) {
              this[lVar8 + 0x5b5] = (DlgShortcutBar)0x0;
              if (*(long *)(this + lVar8 * 8 + 0x2a0) != 0) {
                *(undefined1 *)(*(long *)(this + lVar8 * 8 + 0x2a0) + 0x103) = 0;
              }
            }
            puVar3 = PTR_s_instance_100f7dbe0;
            local_72 = 0;
            local_78 = (uint)param_1;
            local_74 = param_4 < 1;
            pHVar6 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
            uVar7 = (uint)lVar8;
            Hero::AddShortcutToSlot(pHVar6,uVar7,(ActionBarSlot *)&local_78);
            puVar2 = PTR_s_instance_100f7da70;
            CGameSession::SendSetActionBar
                      (*(CGameSession **)PTR_s_instance_100f7da70,uVar7 + 6,local_78,(uint)local_74,
                       (uint)local_72);
            uVar11 = (uint)uVar12;
            if (uVar11 == uVar7) {
              bVar1 = true;
            }
            if (!bVar1) {
              local_78 = 0;
              local_74 = 0;
              pHVar6 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar3);
              Hero::AddShortcutToSlot(pHVar6,uVar11,(ActionBarSlot *)&local_78);
              CGameSession::SendSetActionBar
                        (*(CGameSession **)puVar2,uVar11 + 6,local_78,(uint)local_74,(uint)local_72)
              ;
              tag_Goods::SetCooldown
                        ((tag_Goods *)(*(long *)(this + 0x658) + (uVar12 & 0xffffffff) * 0x58),0);
            }
            UpdateItem(this);
            return 1;
          }
        }
        lVar8 = lVar8 + 1;
        lVar13 = lVar13 + 0x10;
        lVar14 = lVar14 + 0x58;
      } while (lVar8 != 0x24);
      return 0;
    }
  }
  iVar4 = tag_Goods::IsCooldownFinish((tag_Goods *)(*(long *)(this + 0x658) - lVar8));
  if (iVar4 == 0) {
    if (*(long *)(this + 0x298) != 0) {
      *(undefined1 *)(*(long *)(this + 0x298) + 0x103) = 0;
    }
    bVar1 = false;
    *(undefined8 *)(this + 0x298) = 0;
  }
  else {
    bVar1 = false;
  }
  goto LAB_1002bc0b0;
}



// ==== LoadFromCreatePacket @ 10014fc68 ====

/* Unit::LoadFromCreatePacket(INetPacket&) */

void __thiscall Unit::LoadFromCreatePacket(Unit *this,INetPacket *param_1)

{
  ulong uVar1;
  byte bVar2;
  long lVar3;
  long lVar4;
  undefined4 extraout_w10;
  undefined4 uVar5;
  ulong uVar6;
  uint uVar7;
  int iVar8;
  
  LocatableObject::LoadFromCreatePacket((LocatableObject *)this,param_1);
  uVar7 = 1;
  do {
    Object::SetU32Value((Object *)this,uVar7,param_1);
    uVar7 = uVar7 + 1;
  } while (uVar7 != 0x20);
  lVar3 = *(long *)(param_1 + 0x18);
  uVar1 = lVar3 + 1;
  uVar6 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar6) {
    this[0xe0] = *(Unit *)(*(long *)(param_1 + 0x10) + lVar3);
    lVar4 = *(long *)(param_1 + 0x18);
    lVar3 = lVar4 + 1;
    *(long *)(param_1 + 0x18) = lVar3;
    uVar6 = *(ulong *)(param_1 + 0x28);
    uVar1 = lVar4 + 2;
  }
  if (uVar6 < uVar1) {
    uVar7 = 0;
  }
  else {
    uVar7 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + lVar3);
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  *(uint *)(this + 0x578) = *(uint *)(this + 0x578) & 0xfffffffe | uVar7;
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    bVar2 = 0;
  }
  else {
    bVar2 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  (**(code **)(*(long *)this + 400))(this,bVar2 & 1);
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  uVar5 = extraout_w10;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    uVar5 = *(undefined4 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  *(undefined4 *)(this + 0x3b8) = uVar5;
  uVar1 = (**(code **)(*(long *)this + 0x240))(this);
  if ((uVar1 & 1) != 0) {
    StateManager::SetState(*(StateManager **)(this + 0x498),0x90,0);
  }
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  iVar8 = 0x20;
  if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
    iVar8 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (iVar8 == 0) goto LAB_10014fdc0;
  }
  do {
    LoadAndAddAura(this,param_1);
    iVar8 = iVar8 + -1;
  } while (iVar8 != 0);
LAB_10014fdc0:
                    /* WARNING: Could not recover jumptable at 0x00010014fdd8. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(*(long *)this + 0x198))(this);
  return;
}



// ==== SendStartAttack @ 10003760c ====

/* CGameSession::SendStartAttack() */

void __thiscall CGameSession::SendStartAttack(CGameSession *this)

{
  undefined **local_170;
  undefined8 local_168;
  undefined4 *local_160;
  undefined8 local_158;
  undefined8 local_150;
  undefined8 uStack_148;
  undefined2 local_140;
  undefined4 local_13c [65];
  long local_38;
  
  local_38 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_158 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_140 = 0x137;
  local_170 = &PTR_FUN_100e709f8;
  local_168 = 0x100;
  local_13c[0] = 0;
  uStack_148 = 4;
  local_150 = 4;
  local_160 = local_13c;
  CClientSession::SendPacket((CClientSession *)this,(INetPacket *)&local_170);
  local_170 = &PTR_FUN_100e709f8;
  if ((local_160 != (undefined4 *)0x0) && (local_160 != local_13c)) {
    operator_delete__(local_160);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_38) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}



