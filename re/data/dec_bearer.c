// refs to 0x100c9175b:
//   from 10007965c  in BeginCdkRedemption @ 1000793c4
//   from 1007d04ac  in FUN_1007cff70 @ 1007cff70
// refs to 0x100c91763:
//   from 100079680  in BeginCdkRedemption @ 1000793c4
//   from 1007d04bc  in FUN_1007cff70 @ 1007cff70

// ==== BeginCdkRedemption @ 1000793c4 ====

/* WARNING: Type propagation algorithm not settling */
/* WebSession::BeginCdkRedemption(std::string const&) */

ulong __thiscall WebSession::BeginCdkRedemption(WebSession *this,string *param_1)

{
  WebSession *pWVar1;
  WebSession *pWVar2;
  ulong uVar3;
  undefined *puVar4;
  int iVar5;
  size_t sVar6;
  undefined8 *******pppppppuVar7;
  ulong uVar8;
  GLXHttp *this_00;
  undefined8 *puVar9;
  undefined8 *puVar10;
  long lVar11;
  time_t tVar12;
  char cVar13;
  uint uVar14;
  char *pcVar15;
  undefined8 uVar16;
  undefined5 local_108;
  undefined3 uStack_103;
  char acStack_100 [5];
  undefined1 local_fb;
  char local_f1;
  undefined8 local_f0;
  undefined2 uStack_e8;
  char cStack_e6;
  char cStack_e5;
  char cStack_e4;
  undefined1 uStack_e3;
  undefined2 uStack_e2;
  undefined8 local_e0;
  undefined8 *local_d8;
  undefined8 local_d0;
  undefined8 local_c8;
  undefined8 *puStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  void *local_a8;
  undefined8 uStack_a0;
  long local_98;
  undefined8 *******local_90;
  size_t sStack_88;
  undefined8 local_80;
  undefined1 uStack_71;
  undefined5 *local_70;
  undefined8 **local_68;
  
  if (*(int *)(this + 0x580) == 1) {
    return 0;
  }
  pWVar1 = this + 0x580;
  pWVar2 = this + 0x628;
  if (*(long **)(this + 0x628) != (long *)0x0) {
    (**(code **)(**(long **)(this + 0x628) + 8))();
  }
  *(undefined8 *)pWVar2 = 0;
  *(undefined8 *)(this + 0x630) = 0;
  FUN_10007a63c(pWVar1);
  lVar11 = 0;
  if (*(int *)(this + 0x310) - 3U < 3) {
    lVar11 = (ulong)(*(int *)(this + 0x310) - 3U) + 1;
  }
  pcVar15 = (&PTR_s_https___b_auth_worldofchaos_is_100e71390)[lVar11 * 7];
  sVar6 = _strlen(pcVar15);
  if (0x7ffffffffffffff6 < sVar6) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar6 < 0x17) {
    local_80 = CONCAT17((char)sVar6,(undefined7)local_80);
    pppppppuVar7 = &local_90;
  }
  else {
    uVar8 = (sVar6 & 0x7ffffffffffffff8) + 8;
    uVar3 = 0x19;
    if (uVar8 != 0x18) {
      uVar3 = uVar8;
    }
    pppppppuVar7 = operator_new(uVar3);
    local_80 = uVar3 | 0x8000000000000000;
    local_90 = pppppppuVar7;
    sStack_88 = sVar6;
  }
  _memmove(pppppppuVar7,pcVar15,sVar6);
  puVar4 = PTR_s_instance_100f7da70;
  *(undefined1 *)((long)pppppppuVar7 + sVar6) = 0;
  local_a8 = (void *)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  uVar8 = FUN_100079c20(pWVar1,*(long *)PTR_s_instance_100f7da70 + 0x116f0,
                        *(long *)PTR_s_instance_100f7da70 + 0x11708,&local_90,param_1,&local_a8);
  if ((uVar8 & 1) != 0) {
    iVar5 = FUN_100079f98("public_b");
    if (iVar5 != 0) {
      if ((long)local_80 < 0) {
        pppppppuVar7 = local_90;
        sVar6 = sStack_88;
        if (7 < sStack_88) {
          sVar6 = 8;
        }
      }
      else {
        uVar14 = (uint)(char)local_80._7_1_;
        if (7 < local_80._7_1_) {
          uVar14 = 8;
        }
        pppppppuVar7 = &local_90;
        sVar6 = (ulong)uVar14;
      }
      iVar5 = _memcmp(pppppppuVar7,"https://",sVar6);
      if ((sVar6 == 8) && (iVar5 == 0)) {
        this_00 = operator_new(0x100);
        XPlayerLib::GLXHttp::GLXHttp(this_00);
        *(GLXHttp **)pWVar2 = this_00;
        puVar9 = operator_new(0x10);
        *puVar9 = &PTR_FUN_100e70e00;
        puVar10 = operator_new(0x20);
        *puVar10 = &PTR_FUN_100e71550;
        puVar10[1] = this;
        puVar10[2] = OnCdkResponse;
        puVar10[3] = 0;
        puVar9[1] = puVar10;
        FUN_100045e2c(this_00,0,puVar9);
        uVar16 = *(undefined8 *)pWVar2;
        puVar9 = operator_new(0x10);
        *puVar9 = &PTR_FUN_100e70e00;
        puVar10 = operator_new(0x20);
        *puVar10 = &PTR_FUN_100e71550;
        puVar10[1] = this;
        puVar10[2] = OnCdkResponse;
        puVar10[3] = 0;
        puVar9[1] = puVar10;
        FUN_100045e2c(uVar16,1,puVar9);
        uVar16 = *(undefined8 *)pWVar2;
        puVar9 = operator_new(0x10);
        *puVar9 = &PTR_FUN_100e70e00;
        puVar10 = operator_new(0x20);
        *puVar10 = &PTR_FUN_100e71550;
        puVar10[1] = this;
        puVar10[2] = OnCdkResponse;
        puVar10[3] = 0;
        puVar9[1] = puVar10;
        FUN_100045e2c(uVar16,2,puVar9);
        local_b8 = 0;
        uStack_b0 = 0;
        local_c8 = 0;
        local_d0 = 0;
        local_d8 = &local_d0;
        puStack_c0 = &local_b8;
        std::operator+("Bearer ",(string *)(*(long *)puVar4 + 0x11708));
        local_f1 = '\r';
        local_108._0_1_ = s_Authorization_100c91763[0];
        local_108._1_1_ = s_Authorization_100c91763[1];
        local_108._2_1_ = s_Authorization_100c91763[2];
        local_108._3_1_ = s_Authorization_100c91763[3];
        local_108._4_1_ = s_Authorization_100c91763[4];
        uStack_103._0_1_ = s_Authorization_100c91763[5];
        uStack_103._1_1_ = s_Authorization_100c91763[6];
        uStack_103._2_1_ = s_Authorization_100c91763[7];
        acStack_100[0] = s_Authorization_100c91763[8];
        acStack_100[1] = s_Authorization_100c91763[9];
        acStack_100[2] = s_Authorization_100c91763[10];
        acStack_100[3] = s_Authorization_100c91763[0xb];
        acStack_100[4] = s_Authorization_100c91763[0xc];
        local_fb = 0;
        local_70 = &local_108;
        local_68 = &puStack_c0;
        lVar11 = FUN_100083160(&local_68,&local_108,&DAT_100d09a51,&local_70,&uStack_71);
        if (*(char *)(lVar11 + 0x4f) < '\0') {
          operator_delete(*(void **)(lVar11 + 0x38));
          *(undefined8 *)(lVar11 + 0x38) = 0;
          *(undefined8 *)(lVar11 + 0x40) = 0;
          *(undefined8 *)(lVar11 + 0x48) = 0;
        }
        *(ulong *)(lVar11 + 0x40) =
             CONCAT26(uStack_e2,
                      CONCAT15(uStack_e3,
                               CONCAT14(cStack_e4,CONCAT13(cStack_e5,CONCAT12(cStack_e6,uStack_e8)))
                              ));
        *(ulong *)(lVar11 + 0x38) =
             CONCAT17(local_f0._7_1_,
                      CONCAT16(local_f0._6_1_,
                               CONCAT15(local_f0._5_1_,CONCAT14(local_f0._4_1_,(uint)local_f0))));
        *(ulong *)(lVar11 + 0x48) = local_e0;
        local_e0 = local_e0 & 0xffffffffffffff;
        local_f0._0_4_ = (uint)local_f0 & 0xffffff00;
        if ((local_f1 < '\0') &&
           (operator_delete((void *)CONCAT35(uStack_103,local_108)), (long)local_e0 < 0)) {
          operator_delete((void *)CONCAT17(local_f0._7_1_,
                                           CONCAT16(local_f0._6_1_,
                                                    CONCAT15(local_f0._5_1_,
                                                             CONCAT14(local_f0._4_1_,(uint)local_f0)
                                                            ))));
        }
        local_e0._7_1_ = '\f';
        uStack_e8 = 0x7954;
        cStack_e6 = 0x70;
        cStack_e5 = 0x65;
        local_f0._0_4_ = (uint)s_Content_Type_100c91782._0_8_;
        local_f0._4_1_ = SUB81(s_Content_Type_100c91782._0_8_,4);
        local_f0._5_1_ = SUB81(s_Content_Type_100c91782._0_8_,5);
        local_f0._6_1_ = SUB81(s_Content_Type_100c91782._0_8_,6);
        local_f0._7_1_ = SUB81(s_Content_Type_100c91782._0_8_,7);
        cStack_e4 = 0;
        local_68 = (undefined8 **)&local_f0;
        local_108 = SUB85(&puStack_c0,0);
        uStack_103 = (undefined3)((ulong)&puStack_c0 >> 0x28);
        lVar11 = FUN_100083160(&local_108,&local_f0,&DAT_100d09a51,&local_68,&local_70);
        std::string::assign((char *)(lVar11 + 0x38));
        if (local_e0._7_1_ < '\0') {
          operator_delete((void *)CONCAT17(local_f0._7_1_,
                                           CONCAT16(local_f0._6_1_,
                                                    CONCAT15(local_f0._5_1_,
                                                             CONCAT14(local_f0._4_1_,(uint)local_f0)
                                                            ))));
        }
        local_e0._7_1_ = '\x06';
        local_f0._0_4_ = 0x65636341;
        local_f0._4_1_ = 0x70;
        local_f0._5_1_ = 0x74;
        local_f0._6_1_ = 0;
        local_68 = (undefined8 **)&local_f0;
        local_108 = SUB85(&puStack_c0,0);
        uStack_103 = (undefined3)((ulong)&puStack_c0 >> 0x28);
        lVar11 = FUN_100083160(&local_108,&local_f0,&DAT_100d09a51,&local_68,&local_70);
        std::string::assign((char *)(lVar11 + 0x38));
        if (local_e0._7_1_ < '\0') {
          operator_delete((void *)CONCAT17(local_f0._7_1_,
                                           CONCAT16(local_f0._6_1_,
                                                    CONCAT15(local_f0._5_1_,
                                                             CONCAT14(local_f0._4_1_,(uint)local_f0)
                                                            ))));
        }
        local_e0._7_1_ = '\r';
        local_f0._0_4_ = (uint)s_Cache_Control_100c9179f._0_5_;
        local_f0._4_1_ = SUB51(s_Cache_Control_100c9179f._0_5_,4);
        local_f0._5_1_ = (char)s_Cache_Control_100c9179f._5_3_;
        local_f0._6_1_ = SUB31(s_Cache_Control_100c9179f._5_3_,1);
        local_f0._7_1_ = SUB31(s_Cache_Control_100c9179f._5_3_,2);
        uStack_e8 = (undefined2)s_Cache_Control_100c9179f._8_5_;
        cStack_e6 = SUB51(s_Cache_Control_100c9179f._8_5_,2);
        cStack_e5 = SUB51(s_Cache_Control_100c9179f._8_5_,3);
        cStack_e4 = SUB51(s_Cache_Control_100c9179f._8_5_,4);
        uStack_e3 = 0;
        local_68 = (undefined8 **)&local_f0;
        local_108 = SUB85(&puStack_c0,0);
        uStack_103 = (undefined3)((ulong)&puStack_c0 >> 0x28);
        lVar11 = FUN_100083160(&local_108,&local_f0,&DAT_100d09a51,&local_68,&local_70);
        std::string::assign((char *)(lVar11 + 0x38));
        if (local_e0._7_1_ < '\0') {
          operator_delete((void *)CONCAT17(local_f0._7_1_,
                                           CONCAT16(local_f0._6_1_,
                                                    CONCAT15(local_f0._5_1_,
                                                             CONCAT14(local_f0._4_1_,(uint)local_f0)
                                                            ))));
        }
        local_e0 = CONCAT17(10,(undefined7)local_e0);
        uStack_e8 = 0x6e6f;
        local_f0._0_4_ = (uint)s_Connection_100c917b3._0_8_;
        local_f0._4_1_ = SUB81(s_Connection_100c917b3._0_8_,4);
        local_f0._5_1_ = SUB81(s_Connection_100c917b3._0_8_,5);
        local_f0._6_1_ = SUB81(s_Connection_100c917b3._0_8_,6);
        local_f0._7_1_ = SUB81(s_Connection_100c917b3._0_8_,7);
        cStack_e6 = 0;
        local_68 = (undefined8 **)&local_f0;
        local_108 = SUB85(&puStack_c0,0);
        uStack_103 = (undefined3)((ulong)&puStack_c0 >> 0x28);
        lVar11 = FUN_100083160(&local_108,&local_f0,&DAT_100d09a51,&local_68,&local_70);
        std::string::assign((char *)(lVar11 + 0x38));
        if ((long)local_e0 < 0) {
          operator_delete((void *)CONCAT17(local_f0._7_1_,
                                           CONCAT16(local_f0._6_1_,
                                                    CONCAT15(local_f0._5_1_,
                                                             CONCAT14(local_f0._4_1_,(uint)local_f0)
                                                            ))));
        }
        if ((long)local_80 < 0) {
          FUN_10000f614(&local_f0,local_90,sStack_88);
        }
        else {
          uStack_e8 = (undefined2)sStack_88;
          cStack_e6 = (char)(sStack_88 >> 0x10);
          cStack_e5 = (char)(sStack_88 >> 0x18);
          cStack_e4 = (char)(sStack_88 >> 0x20);
          uStack_e3 = (undefined1)(sStack_88 >> 0x28);
          uStack_e2 = (undefined2)(sStack_88 >> 0x30);
          local_f0._0_4_ = (uint)local_90;
          local_f0._4_1_ = (char)((ulong)local_90 >> 0x20);
          local_f0._5_1_ = (char)((ulong)local_90 >> 0x28);
          local_f0._6_1_ = (char)((ulong)local_90 >> 0x30);
          local_f0._7_1_ = (char)((ulong)local_90 >> 0x38);
          local_e0 = local_80;
        }
        do {
          lVar11 = (long)local_e0._7_1_;
          if (lVar11 < 0) {
            lVar11 = CONCAT26(uStack_e2,
                              CONCAT15(uStack_e3,
                                       CONCAT14(cStack_e4,
                                                CONCAT13(cStack_e5,CONCAT12(cStack_e6,uStack_e8)))))
            ;
            if (lVar11 == 0) goto LAB_100079a28;
          }
          else if (local_e0._7_1_ == '\0') goto LAB_100079a28;
          if ((long)local_e0 < 0) {
            if (*(char *)(CONCAT17(local_f0._7_1_,
                                   CONCAT16(local_f0._6_1_,
                                            CONCAT15(local_f0._5_1_,
                                                     CONCAT14(local_f0._4_1_,(uint)local_f0)))) +
                         lVar11 + -1) != '/') goto LAB_100079a28;
            cVar13 = (char)uStack_e8;
          }
          else {
            cVar13 = local_e0._7_1_;
            if ((&local_f1)[lVar11] != '/') goto LAB_100079a28;
          }
          std::string::resize((ulong)&local_f0,cVar13 + -1);
        } while( true );
      }
    }
    *(undefined4 *)(this + 0x580) = 0;
    pWVar2 = this + 0x588;
    if ((char)this[0x59f] < '\0') {
      operator_delete(*(void **)pWVar2);
    }
    *(undefined8 *)pWVar2 = 0;
    *(undefined8 *)(this + 0x590) = 0;
    *(undefined8 *)(this + 0x598) = 0;
    if ((char)this[0x5b7] < '\0') {
      operator_delete(*(void **)(this + 0x5a0));
    }
    *(undefined4 *)(this + 0x5c4) = 0;
    *(undefined8 *)(this + 0x5a8) = 0;
    *(undefined8 *)(this + 0x5a0) = 0;
    *(undefined8 *)(this + 0x5b8) = 0;
    *(undefined8 *)(this + 0x5b0) = 0;
    this[0x5c0] = (WebSession)0x0;
    if ((char)this[0x5df] < '\0') {
      operator_delete(*(void **)(this + 0x5c8));
    }
    *(undefined8 *)(this + 0x5c8) = 0;
    *(undefined8 *)(this + 0x5d0) = 0;
    *(undefined8 *)(this + 0x5d8) = 0;
    *(undefined4 *)pWVar1 = 3;
    std::string::assign((char *)pWVar2);
  }
  uVar8 = 0;
LAB_10007996c:
  if (local_98 < 0) {
    operator_delete(local_a8);
  }
  if ((long)local_80 < 0) {
    operator_delete(local_90);
  }
  return uVar8;
LAB_100079a28:
  std::string::append((char *)&local_f0);
  tVar12 = _time((time_t *)0x0);
  *(time_t *)(this + 0x630) = tVar12;
  uVar8 = XPlayerLib::GLXHttp::SendByPost
                    (*(GLXHttp **)(this + 0x628),(string *)&local_f0,(string *)&local_a8,
                     (map *)&local_d8,(map *)&puStack_c0);
  if ((uVar8 & 1) == 0) {
    if (*(long **)pWVar2 != (long *)0x0) {
      (**(code **)(**(long **)pWVar2 + 8))();
    }
    *(undefined8 *)(this + 0x628) = 0;
    *(undefined4 *)(this + 0x580) = 0;
    pWVar2 = this + 0x588;
    if ((char)this[0x59f] < '\0') {
      operator_delete(*(void **)pWVar2);
    }
    *(undefined8 *)pWVar2 = 0;
    *(undefined8 *)(this + 0x590) = 0;
    *(undefined8 *)(this + 0x598) = 0;
    if ((char)this[0x5b7] < '\0') {
      operator_delete(*(void **)(this + 0x5a0));
    }
    *(undefined4 *)(this + 0x5c4) = 0;
    *(undefined8 *)(this + 0x5a8) = 0;
    *(undefined8 *)(this + 0x5a0) = 0;
    *(undefined8 *)(this + 0x5b8) = 0;
    *(undefined8 *)(this + 0x5b0) = 0;
    this[0x5c0] = (WebSession)0x0;
    if ((char)this[0x5df] < '\0') {
      operator_delete(*(void **)(this + 0x5c8));
    }
    *(undefined8 *)(this + 0x5c8) = 0;
    *(undefined8 *)(this + 0x5d0) = 0;
    *(undefined8 *)(this + 0x5d8) = 0;
    *(undefined4 *)pWVar1 = 3;
    std::string::assign((char *)pWVar2);
  }
  if ((long)local_e0 < 0) {
    operator_delete((void *)CONCAT17(local_f0._7_1_,
                                     CONCAT16(local_f0._6_1_,
                                              CONCAT15(local_f0._5_1_,
                                                       CONCAT14(local_f0._4_1_,(uint)local_f0)))));
  }
  local_f0._0_4_ = (uint)&local_d0;
  local_f0._4_1_ = (char)((ulong)&local_d0 >> 0x20);
  local_f0._5_1_ = (char)((ulong)&local_d0 >> 0x28);
  local_f0._6_1_ = (char)((ulong)&local_d0 >> 0x30);
  local_f0._7_1_ = (char)((ulong)&local_d0 >> 0x38);
  FUN_1000807f0(&local_f0,local_d0);
  local_d8 = &local_b8;
  FUN_1000807f0(&local_d8,local_b8);
  goto LAB_10007996c;
}



// ==== FUN_1007cff70 @ 1007cff70 ====

/* WARNING: Type propagation algorithm not settling */

undefined8
FUN_1007cff70(undefined8 *param_1,undefined8 *param_2,long param_3,undefined8 ****param_4)

{
  string *psVar1;
  size_t sVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  byte bVar5;
  string sVar6;
  char cVar7;
  char cVar8;
  bool bVar9;
  int iVar10;
  ulong uVar11;
  long *plVar12;
  long lVar13;
  long lVar14;
  string *psVar15;
  long *plVar16;
  undefined8 ****ppppuVar17;
  long *plVar18;
  ulong uVar19;
  long *plVar20;
  undefined8 ****local_a8 [2];
  char local_91;
  undefined8 ****local_90;
  undefined8 uStack_88;
  undefined7 local_80;
  char cStack_79;
  undefined1 uStack_71;
  undefined8 ****local_70;
  undefined8 ****local_68;
  
  ppppuVar17 = param_4 + 1;
  local_90 = ppppuVar17;
  FUN_1000807f0(&local_90,*ppppuVar17);
  param_4[1] = (undefined8 ***)0x0;
  param_4[2] = (undefined8 ***)0x0;
  *param_4 = ppppuVar17;
  cVar8 = *(char *)((long)param_1 + 0x17);
  uVar19 = (ulong)cVar8;
  uVar11 = uVar19;
  if ((long)uVar19 < 0) {
    uVar11 = param_1[1];
  }
  if (uVar11 == 0) {
    return 1;
  }
  cStack_79 = 6;
  local_90 = (undefined8 ****)CONCAT17(local_90._7_1_,0x6e6f69746361);
  plVar16 = (long *)(param_3 + 8);
  plVar18 = (long *)*plVar16;
  plVar20 = plVar18;
  do {
    if (plVar20 == (long *)0x0) {
      return 0;
    }
    while( true ) {
      plVar12 = (long *)plVar20[4];
      uVar11 = plVar20[5];
      if (-1 < (char)*(byte *)((long)plVar20 + 0x37)) {
        plVar12 = plVar20 + 4;
        uVar11 = (ulong)*(byte *)((long)plVar20 + 0x37);
      }
      sVar2 = uVar11;
      if (5 < uVar11) {
        sVar2 = 6;
      }
      iVar10 = _memcmp(&local_90,plVar12,sVar2);
      bVar9 = 6 < uVar11;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (bVar9) break;
      iVar10 = _memcmp(plVar12,&local_90,sVar2);
      bVar9 = uVar11 < 6;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (!bVar9) {
        if (plVar20 == plVar16) {
          return 0;
        }
        plVar12 = plVar20 + 7;
        cVar7 = *(char *)((long)plVar20 + 0x4f);
        if (cVar7 < '\0') {
          if (((plVar20[8] != 0xf) ||
              (*(long *)*plVar12 != 0x75736e6f63746567 ||
               *(long *)(*plVar12 + 7) != 0x6f666e6964656d75)) &&
             ((plVar20[8] != 0x10 ||
              (*(long *)*plVar12 != 0x6372657375746567 ||
               ((long *)*plVar12)[1] != 0x7265746361726168)))) {
            if (plVar20[8] != 0x10) {
              return 0;
            }
            plVar12 = (long *)*plVar12;
LAB_1007d0190:
            lVar13 = plVar12[1];
            bVar9 = *plVar12 == 0x6372657375746567;
            lVar14 = 0x726f746361726168;
            goto LAB_1007d01e8;
          }
        }
        else if (cVar7 == '\x0f') {
          lVar13 = *(long *)((long)plVar20 + 0x3f);
          bVar9 = *plVar12 == 0x75736e6f63746567;
          lVar14 = 0x6f666e6964656d75;
LAB_1007d01e8:
          if (!bVar9 || lVar13 != lVar14) {
            return 0;
          }
        }
        else {
          if (cVar7 != '\x10') {
            return 0;
          }
          if (*plVar12 != 0x6372657375746567 || plVar20[8] != 0x7265746361726168)
          goto LAB_1007d0190;
        }
        cStack_79 = 4;
        local_90 = (undefined8 ****)CONCAT35(local_90._5_3_,0x72657375);
        plVar20 = plVar18;
        goto LAB_1007d0218;
      }
      plVar20 = (long *)plVar20[1];
      if (plVar20 == (long *)0x0) {
        return 0;
      }
    }
    plVar20 = (long *)*plVar20;
  } while( true );
LAB_1007d0218:
  do {
    plVar12 = (long *)plVar20[4];
    uVar11 = plVar20[5];
    if (-1 < (char)*(byte *)((long)plVar20 + 0x37)) {
      plVar12 = plVar20 + 4;
      uVar11 = (ulong)*(byte *)((long)plVar20 + 0x37);
    }
    sVar2 = uVar11;
    if (3 < uVar11) {
      sVar2 = 4;
    }
    iVar10 = _memcmp(&local_90,plVar12,sVar2);
    bVar9 = 4 < uVar11;
    if (iVar10 != 0) {
      bVar9 = iVar10 < 0;
    }
    if (bVar9) {
      plVar20 = (long *)*plVar20;
    }
    else {
      iVar10 = _memcmp(plVar12,&local_90,sVar2);
      bVar9 = uVar11 < 4;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      plVar12 = plVar20;
      if (!bVar9) break;
      plVar20 = (long *)plVar20[1];
    }
    plVar12 = plVar16;
  } while (plVar20 != (long *)0x0);
  cStack_79 = 3;
  local_90 = (undefined8 ****)CONCAT44(local_90._4_4_,0x696767);
  do {
    while( true ) {
      plVar20 = (long *)plVar18[4];
      uVar11 = plVar18[5];
      if (-1 < (char)*(byte *)((long)plVar18 + 0x37)) {
        plVar20 = plVar18 + 4;
        uVar11 = (ulong)*(byte *)((long)plVar18 + 0x37);
      }
      sVar2 = uVar11;
      if (2 < uVar11) {
        sVar2 = 3;
      }
      iVar10 = _memcmp(&local_90,plVar20,sVar2);
      bVar9 = 3 < uVar11;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      if (bVar9) break;
      iVar10 = _memcmp(plVar20,&local_90,sVar2);
      bVar9 = uVar11 < 3;
      if (iVar10 != 0) {
        bVar9 = iVar10 < 0;
      }
      plVar20 = plVar18;
      if ((!bVar9) || (plVar18 = (long *)plVar18[1], plVar20 = plVar16, plVar18 == (long *)0x0))
      goto LAB_1007d0348;
    }
    plVar18 = (long *)*plVar18;
    plVar20 = plVar16;
  } while (plVar18 != (long *)0x0);
LAB_1007d0348:
  bVar5 = *(byte *)((long)param_2 + 0x17);
  sVar2 = param_2[1];
  if (-1 < (char)bVar5) {
    sVar2 = (ulong)bVar5;
  }
  uVar11 = param_1[1];
  if (-1 < cVar8) {
    uVar11 = uVar19;
  }
  if (sVar2 != uVar11) {
    return 0;
  }
  puVar3 = (void *)*param_2;
  if (-1 < (char)bVar5) {
    puVar3 = param_2;
  }
  puVar4 = (void *)*param_1;
  if (-1 < cVar8) {
    puVar4 = param_1;
  }
  iVar10 = _memcmp(puVar3,puVar4,sVar2);
  if (iVar10 != 0) {
    return 0;
  }
  sVar2 = uVar11;
  if (7 < uVar11) {
    sVar2 = 8;
  }
  iVar10 = _memcmp(puVar4,"https://",sVar2);
  if (plVar12 == plVar16) {
    return 0;
  }
  if (uVar11 < 8) {
    return 0;
  }
  if (iVar10 != 0) {
    return 0;
  }
  lVar13 = (long)*(char *)((long)param_1 + 0x2f);
  if (lVar13 < 0) {
    lVar13 = param_1[4];
  }
  if (lVar13 == 0) {
    return 0;
  }
  uVar11 = FUN_100032acc(plVar12 + 7,param_1 + 3);
  if (plVar20 == plVar16) {
    return 0;
  }
  if ((uVar11 & 1) == 0) {
    uVar11 = FUN_10007e9b0(plVar20 + 7,"51141");
    if ((uVar11 & 1) != 0) {
      return 0;
    }
    cVar8 = *(char *)((long)param_1 + 0x47);
    if ((long)cVar8 < 0) {
      if (param_1[7] - 0x801 < 0xfffffffffffff800) {
        return 0;
      }
    }
    else if (cVar8 == '\0') {
      return 0;
    }
    uVar11 = 0;
    psVar1 = (string *)(param_1 + 6);
    while( true ) {
      uVar19 = (long)cVar8;
      if (cVar8 < '\0') {
        uVar19 = param_1[7];
      }
      if (uVar19 <= uVar11) break;
      psVar15 = psVar1;
      if (cVar8 < '\0') {
        psVar15 = *(string **)psVar1;
      }
      sVar6 = psVar15[uVar11];
      if (((9 < (byte)((char)sVar6 - 0x30U) && 0x19 < (byte)(((byte)sVar6 & 0xdf) + 0xbf)) &&
          (sVar6 != (string)0x5f)) && (sVar6 != (string)0x2d)) {
        return 0;
      }
      uVar11 = uVar11 + 1;
    }
    std::operator+("Bearer ",psVar1);
    FUN_10001e3dc(local_a8,"Authorization");
    local_70 = local_a8;
    local_68 = param_4;
    lVar13 = FUN_100083160(&local_68,local_a8,&DAT_100d484b0,&local_70,&uStack_71);
    if (*(char *)(lVar13 + 0x4f) < '\0') {
      operator_delete(*(void **)(lVar13 + 0x38));
      *(undefined8 *)(lVar13 + 0x38) = 0;
      *(undefined8 *)(lVar13 + 0x40) = 0;
      *(undefined8 *)(lVar13 + 0x48) = 0;
    }
    *(undefined8 *)(lVar13 + 0x40) = uStack_88;
    *(undefined8 *****)(lVar13 + 0x38) = local_90;
    *(ulong *)(lVar13 + 0x48) = CONCAT17(cStack_79,local_80);
    cStack_79 = '\0';
    local_90 = (undefined8 ****)((ulong)local_90 & 0xffffffffffffff00);
    if ((local_91 < '\0') && (operator_delete(local_a8[0]), cStack_79 < '\0')) {
      operator_delete(local_90);
    }
    FUN_10001e3dc(&local_90,"Cache-Control");
    local_a8[0] = param_4;
    local_68 = &local_90;
    lVar13 = FUN_100083160(local_a8,&local_90,&DAT_100d484b0,&local_68,&local_70);
    std::string::assign((char *)(lVar13 + 0x38));
    if (-1 < cStack_79) {
      return 1;
    }
    operator_delete(local_90);
    return 1;
  }
  return 0;
}



