// ==== Receive @ 100052a68 ====

/* WARNING: Type propagation algorithm not settling */
/* PersonalLoot::Receive(INetPacket&) */

void PersonalLoot::Receive(INetPacket *param_1)

{
  ulonglong uVar1;
  bool bVar2;
  uint uVar3;
  char *pcVar4;
  ulonglong uVar5;
  Creature *this;
  LocatableObject *this_00;
  undefined8 *puVar6;
  byte bVar7;
  ulong uVar8;
  undefined8 *puVar9;
  char cVar10;
  ulong uVar11;
  long lVar12;
  long lVar13;
  undefined1 extraout_b0;
  undefined1 extraout_var;
  undefined1 extraout_var_00;
  undefined1 extraout_var_01;
  uint local_158;
  byte local_151;
  ulonglong local_150;
  ulonglong uStack_148;
  undefined8 uStack_140;
  undefined1 uStack_138;
  undefined7 local_137;
  char cStack_130;
  undefined8 uStack_12f;
  uint local_124;
  char local_120;
  undefined2 uStack_11f;
  void *local_118;
  void *local_110;
  undefined8 uStack_108;
  undefined2 local_100;
  undefined6 uStack_f8;
  undefined2 local_f2;
  undefined6 uStack_f0;
  void *local_e8;
  undefined8 uStack_e0;
  long local_d8;
  void *pvStack_d0;
  undefined8 local_c8;
  long lStack_c0;
  void *local_b8;
  undefined8 uStack_b0;
  long local_a8;
  void *pvStack_a0;
  undefined8 local_98;
  long lStack_90;
  undefined2 local_88;
  undefined2 local_86;
  undefined1 local_84;
  undefined4 local_80;
  char *local_78;
  char *local_70;
  char *local_68;
  undefined1 uStack_59;
  ulonglong *local_58;
  
  lVar13 = *(long *)(param_1 + 0x28);
  lVar12 = *(long *)(param_1 + 0x18);
  uVar11 = lVar13 - lVar12;
  if (uVar11 - 0x32d8 < 0xffffffffffffcd2a) {
    return;
  }
  pcVar4 = operator_new(uVar11);
  local_78 = pcVar4;
  local_68 = pcVar4 + uVar11;
  _bzero(pcVar4,uVar11);
  local_70 = pcVar4;
  if (lVar13 != lVar12) {
    uVar8 = 0;
    do {
      if (lVar12 + 1U <= *(ulong *)(param_1 + 0x28)) {
        local_78[uVar8] = *(char *)(*(long *)(param_1 + 0x10) + lVar12);
        lVar12 = *(long *)(param_1 + 0x18) + 1;
        *(long *)(param_1 + 0x18) = lVar12;
      }
      uVar8 = uVar8 + 1;
      local_70 = local_78;
    } while (uVar11 != uVar8);
  }
  cVar10 = '\x04';
  if (DAT_100fdb560 == '\0') {
    cVar10 = '\x05';
  }
  if ((cVar10 != *local_70) || (local_70[1] == '\x06')) goto LAB_100052fb8;
  uStack_f0 = 0;
  uStack_f8 = 0;
  local_f2 = 0;
  uStack_148 = 0;
  local_150 = 0;
  uStack_138 = 0;
  uStack_140 = 0;
  uStack_12f = 0;
  local_137 = 0;
  cStack_130 = '\0';
  local_124 = 0;
  local_120 = '\0';
  uStack_11f = 0;
  local_110 = (void *)0x0;
  uStack_108 = 0;
  local_118 = (void *)0x0;
  local_100 = 0;
  uStack_e0 = 0;
  local_e8 = (void *)0x0;
  pvStack_d0 = (void *)0x0;
  local_d8 = 0;
  lStack_c0 = 0;
  local_c8 = 0;
  uStack_b0 = 0;
  local_b8 = (void *)0x0;
  pvStack_a0 = (void *)0x0;
  local_a8 = 0;
  lStack_90 = 0;
  local_98 = 0;
  local_88 = 0;
  local_86 = 5;
  local_84 = 0;
  local_80 = 0;
  local_151 = 0;
  local_158 = 0;
  local_70 = pcVar4 + uVar11;
  uVar11 = FUN_100053110(&local_78,&local_150,&local_151,&local_158);
  if ((uVar11 & 1) != 0) {
    puVar9 = &DAT_100fdb570;
    if (DAT_100fdb570 != (undefined8 *)0x0) {
      puVar6 = DAT_100fdb570;
      do {
        while (*(uint *)(puVar6 + 4) <= local_158) {
          puVar9 = puVar6;
          if (local_158 <= *(uint *)(puVar6 + 4)) goto joined_r0x000100052c0c;
          puVar6 = (undefined8 *)puVar6[1];
          if (puVar6 == (undefined8 *)0x0) goto LAB_100052f80;
        }
        puVar6 = (undefined8 *)*puVar6;
        puVar9 = &DAT_100fdb570;
      } while (puVar6 != (undefined8 *)0x0);
    }
joined_r0x000100052c0c:
    if (local_158 == 0) {
      uVar5 = local_150;
      if (local_151 == 1) {
LAB_100052cc4:
        if (((DAT_100fdb5e0 == '\x01') && (uVar5 != 0)) &&
           (lVar12 = FUN_100050678(), uVar5 = local_150, uVar11 = DAT_100fdb5d8, lVar12 != 0)) {
          puVar9 = &DAT_100fdb550;
          if (DAT_100fdb550 != (undefined8 *)0x0) {
            puVar6 = DAT_100fdb550;
            do {
              while ((ulong)puVar6[4] <= local_150) {
                puVar9 = puVar6;
                if ((local_150 <= (ulong)puVar6[4]) ||
                   (puVar6 = (undefined8 *)puVar6[1], puVar9 = &DAT_100fdb550,
                   puVar6 == (undefined8 *)0x0)) goto LAB_100052d34;
              }
              puVar6 = (undefined8 *)*puVar6;
              puVar9 = &DAT_100fdb550;
            } while (puVar6 != (undefined8 *)0x0);
          }
LAB_100052d34:
          if (local_151 == 3) {
            if (((undefined8 **)puVar9 != &DAT_100fdb550) && (*(char *)(puVar9 + 0x23) == '\x01')) {
              *(undefined1 *)(puVar9 + 0x23) = 0;
              goto LAB_100052dac;
            }
          }
          else {
            if (DAT_100fdb5d8 == local_150) {
              if ((undefined8 **)puVar9 != &DAT_100fdb550) goto LAB_100052dac;
            }
            else {
              if ((((undefined8 **)puVar9 == &DAT_100fdb550) || (uStack_148 == 0)) ||
                 ((puVar9[6] != uStack_148 ||
                  ((7 < local_151 || ((1 << (ulong)(local_151 & 0x1f) & 0xa2U) == 0))))))
              goto LAB_100052f80;
LAB_100052dac:
              if (((puVar9[6] != 0) && (uStack_148 != 0)) && (puVar9[6] != uStack_148))
              goto LAB_100052f80;
            }
            local_58 = &local_150;
            lVar12 = FUN_100056b60(&DAT_100fdb548,&DAT_100fdb548,&DAT_100d09708,&local_58,&uStack_59
                                  );
            if ((uStack_148 != *(ulonglong *)(lVar12 + 0x30)) ||
               (*(uint *)(lVar12 + 0x54) <= local_124)) {
              if ((local_158 == *(uint *)(lVar12 + 0xfc)) &&
                 (local_151 == *(byte *)(lVar12 + 0x100))) {
                *(undefined4 *)(lVar12 + 0x104) = 0;
              }
              FUN_100053c40(lVar12 + 0x28,&local_150);
              bVar7 = local_151;
              if (((local_151 == 1) && (uVar11 == uVar5)) && (bVar7 = 1, DAT_100fdb5f0 == local_150)
                 ) {
                DAT_100fdb605 = 1;
                FUN_100052108();
                bVar7 = local_151;
              }
              if ((bVar7 == 1) && (uVar11 == uVar5)) {
                DAT_100fdb5fa = 0;
              }
              this = (Creature *)FUN_100050678(local_150);
              if (this != (Creature *)0x0) {
                Creature::RefreshLootState(this);
              }
              uVar1 = DAT_100fdb5e8;
              if ((DAT_100fdb5e8 == local_150) && (DAT_100f83940 == local_151)) {
                if (((local_151 == 3) && (uStack_12f._1_1_ == '\0')) && (uStack_148 != 0)) {
                  this_00 = (LocatableObject *)
                            ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
                  if (this_00 != (LocatableObject *)0x0) {
                    uVar3 = (**(code **)(*(long *)this_00 + 0x240))(this_00);
                    if (this == (Creature *)0x0) {
                      uVar3 = 1;
                    }
                    if (((uVar3 & 1) == 0) &&
                       (LocatableObject::GetDistanceFrom(this_00,(LocatableObject *)this),
                       !NAN((float)CONCAT13(extraout_var_01,
                                            CONCAT12(extraout_var_00,
                                                     CONCAT11(extraout_var,extraout_b0)))) &&
                       (float)CONCAT13(extraout_var_01,
                                       CONCAT12(extraout_var_00,CONCAT11(extraout_var,extraout_b0)))
                       < 10.0)) {
                      DAT_100f83940 = 4;
                      DAT_100fdb60c = 0;
                      CGameSession::SendPersonalLoot
                                (*(CGameSession **)PTR_s_instance_100f7da70,'\x04',local_150,
                                 uStack_148,0,0,0);
LAB_1000530a4:
                      bVar2 = false;
                      goto LAB_100052f74;
                    }
                  }
                  bVar2 = false;
                  DAT_100fdb5e8 = 0;
                  DAT_100f83940 = 0xffffffff;
                }
                else {
                  DAT_100fdb5e8 = 0;
                  DAT_100f83940 = 0xffffffff;
                  if (((local_151 == 4) && (uStack_12f._1_1_ == '\0')) &&
                     ((char)uStack_12f == '\x01')) {
                    CGameSession::SendLootBody
                              (*(CGameSession **)PTR_s_instance_100f7da70,uVar1,true);
                    goto LAB_100052f80;
                  }
                  if (uStack_12f._2_1_ != '\x01') goto LAB_1000530a4;
                  if (((local_151 == 2) && (uStack_12f._1_1_ == '\0')) && (cStack_130 == '\x01')) {
                    bVar2 = true;
                  }
                  else {
                    bVar2 = false;
                    if ((local_151 == 4) && (bVar2 = false, (char)uStack_12f == '\x02')) {
                      bVar2 = uStack_12f._1_1_ == '\0' || uStack_12f._1_1_ == '\x04';
                    }
                  }
                }
              }
              else {
                bVar2 = false;
              }
LAB_100052f74:
              if (uVar11 == uVar5) {
                RefreshPersonalLootUI(bVar2);
              }
            }
          }
        }
      }
    }
    else if (((((undefined8 **)puVar9 != &DAT_100fdb570) && (*(byte *)(puVar9 + 5) == local_151)) &&
             (puVar9[6] == local_150)) &&
            (((puVar9[7] == 0 || (uStack_148 == 0)) || (puVar9[7] == uStack_148)))) {
      uVar5 = puVar9[6];
      bVar7 = *(byte *)(puVar9 + 5);
      if (local_120 != '\x01') {
        FUN_10005049c(&DAT_100fdb568);
        uVar5 = local_150;
        bVar7 = local_151;
      }
      if (bVar7 != 0) goto LAB_100052cc4;
      if (((DAT_100fdb5f9 == '\x01') && (uVar5 == 0)) &&
         ((uStack_148 == 0 && (uStack_12f._1_1_ == '\0')))) {
        DAT_100fdb5e0 = '\x01';
      }
      DAT_100fdb5f9 = '\0';
    }
  }
LAB_100052f80:
  if (lStack_90 < 0) {
    operator_delete(pvStack_a0);
  }
  if (local_a8 < 0) {
    operator_delete(local_b8);
  }
  if (lStack_c0 < 0) {
    operator_delete(pvStack_d0);
  }
  if (local_d8 < 0) {
    operator_delete(local_e8);
  }
  if (local_118 != (void *)0x0) {
    local_110 = local_118;
    operator_delete(local_118);
  }
  local_70 = local_78;
  if (local_78 == (char *)0x0) {
    return;
  }
LAB_100052fb8:
  operator_delete(local_70);
  return;
}
