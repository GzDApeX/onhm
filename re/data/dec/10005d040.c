// ==== HandleLootMsg @ 10005d040 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleLootMsg(INetPacket&) */

void __thiscall CGameSession::HandleLootMsg(CGameSession *this,INetPacket *param_1)

{
  short *psVar1;
  short *******pppppppsVar2;
  size_t sVar3;
  char *******pppppppcVar4;
  undefined8 *******pppppppuVar5;
  byte bVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  long lVar10;
  undefined8 *******pppppppuVar11;
  void *pvVar12;
  short *******pppppppsVar13;
  short *psVar14;
  short *******pppppppsVar15;
  undefined8 *puVar16;
  long *plVar17;
  int extraout_w1;
  char *pcVar18;
  ulong uVar19;
  ulong uVar20;
  ulong uVar21;
  ulong uVar22;
  long lVar23;
  ulong uVar24;
  ulonglong uVar25;
  ulonglong unaff_x21;
  Item *unaff_x22;
  uint unaff_w23;
  uint unaff_w24;
  uint uVar26;
  uint unaff_w28;
  short *******local_1e0;
  ulong uStack_1d8;
  undefined8 local_1d0;
  char *******local_1c8;
  ulong local_1c0;
  ulong local_1b8;
  short *******local_1b0;
  ulong uStack_1a8;
  ulong local_1a0;
  undefined8 *******local_198;
  undefined7 local_190;
  undefined1 uStack_189;
  undefined7 local_188;
  byte bStack_181;
  undefined7 local_180;
  undefined1 uStack_179;
  undefined7 uStack_178;
  char acStack_16f [255];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if ((*(char *)(*(long *)PTR_s_instance_100f7db88 + 0x11c) != '\x01') ||
     (lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0), lVar10 == 0))
  goto LAB_10005e148;
  local_198 = (undefined8 *******)0x0;
  local_190 = 0;
  uStack_189 = 0;
  local_188 = 0;
  bStack_181 = 0;
  local_1b0 = (short *******)0x0;
  uStack_1a8 = 0;
  local_1a0 = 0;
  uVar19 = *(ulong *)(param_1 + 0x28);
  uVar24 = *(ulong *)(param_1 + 0x18);
  uVar22 = uVar19 - uVar24;
  if (3 < uVar22) {
    uVar20 = uVar24 + 4;
    uVar21 = uVar24;
    if (uVar19 < uVar20) {
joined_r0x00010005d588:
      if (uVar22 < 0x14) goto LAB_10005e138;
      uVar24 = uVar21 + 8;
      if (uVar24 <= uVar19) {
        unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar21);
        *(ulong *)(param_1 + 0x18) = uVar24;
        uVar21 = uVar24;
      }
      uVar24 = uVar21 + 4;
      if (uVar24 <= uVar19) {
        *(ulong *)(param_1 + 0x18) = uVar24;
        uVar22 = uVar21 + 8;
        uVar21 = uVar24;
        uVar24 = uVar22;
      }
      uVar22 = uVar24;
      if (uVar24 <= uVar19) {
        *(ulong *)(param_1 + 0x18) = uVar24;
        uVar22 = uVar24 + 4;
        uVar21 = uVar24;
      }
      if (uVar22 <= uVar19) {
        unaff_w24 = *(uint *)(*(long *)(param_1 + 0x10) + uVar21);
        *(ulong *)(param_1 + 0x18) = uVar22;
      }
      local_1c8 = (char *******)0x0;
      local_1c0 = 0;
      local_1b8 = 0;
      uVar24 = FUN_10005e2a0(param_1,&local_1c8);
      if ((uVar24 & 1) == 0) goto LAB_10005e128;
      uVar25 = *(ulonglong *)(lVar10 + 8);
      if (uVar25 == unaff_x21) {
        iVar7 = 0x1fe;
      }
      else {
        uVar24 = local_1c0;
        if (-1 < (long)local_1b8) {
          uVar24 = local_1b8 >> 0x38;
        }
        if (uVar24 == 0) {
          lVar10 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x21);
          if (lVar10 == 0) goto LAB_10005e128;
          std::string::assign((char *)&local_1c8);
        }
        iVar7 = 0x1fd;
      }
      CStringManager::GetString(iVar7);
      std::string::assign((char *)&local_198);
      if (unaff_w24 < 2) {
        pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
      }
      else {
        pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
      }
      _sprintf(acStack_16f,pcVar18);
      uVar24 = FUN_10005e464(&local_198,"[%s]",0);
      if (uVar24 != 0xffffffffffffffff) {
        std::string::replace((ulong)&local_198,uVar24,(char *)0x4);
      }
      if ((uVar25 != unaff_x21) &&
         (uVar24 = FUN_10005e464(&local_198,"%s",0), uVar24 != 0xffffffffffffffff)) {
        pppppppcVar4 = local_1c8;
        if (-1 < (long)local_1b8) {
          pppppppcVar4 = (char *******)&local_1c8;
        }
        std::string::replace((ulong)&local_198,uVar24,(char *)0x2,(ulong)pppppppcVar4);
      }
LAB_10005e0c8:
      if ((long)local_1b8 < 0) {
        operator_delete(local_1c8);
      }
    }
    else {
      lVar23 = *(long *)(param_1 + 0x10);
      iVar7 = *(int *)(lVar23 + uVar24);
      *(ulong *)(param_1 + 0x18) = uVar20;
      if (iVar7 < 3) {
        uVar21 = uVar20;
        uVar22 = uVar19 - uVar20;
        if (iVar7 == 0) goto joined_r0x00010005d588;
        if (iVar7 != 1) {
          if (iVar7 == 2) {
            local_1c8 = (char *******)0x0;
            local_1c0 = 0;
            local_1b8 = 0;
            lVar23 = FUN_10005c8dc(param_1,&local_1c8);
            uVar22 = *(ulong *)(lVar23 + 0x18);
            uVar24 = uVar22 + 4;
            uVar20 = *(ulong *)(lVar23 + 0x28);
            uVar19 = uVar24;
            if (uVar24 <= uVar20) {
              *(ulong *)(lVar23 + 0x18) = uVar24;
              uVar19 = uVar22 + 8;
              uVar22 = uVar24;
            }
            if (uVar19 <= uVar20) {
              *(ulong *)(lVar23 + 0x18) = uVar19;
              uVar22 = uVar19;
              uVar19 = uVar19 + 4;
            }
            if (uVar19 <= uVar20) {
              unaff_w23 = *(uint *)(*(long *)(lVar23 + 0x10) + uVar22);
              *(ulong *)(lVar23 + 0x18) = uVar19;
            }
            pppppppcVar4 = local_1c8;
            if (-1 < (long)local_1b8) {
              pppppppcVar4 = (char *******)&local_1c8;
            }
            pcVar18 = (char *)(lVar10 + 0x1d8);
            if (*(char *)(lVar10 + 0x1ef) < '\0') {
              pcVar18 = *(char **)pcVar18;
            }
            iVar9 = _strcmp((char *)pppppppcVar4,pcVar18);
            iVar7 = 0x460;
            if (iVar9 == 0) {
              iVar7 = 0x461;
            }
            CStringManager::GetString(iVar7);
            std::string::assign((char *)&local_198);
            if (unaff_w23 < 2) {
              pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
            }
            else {
              pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
            }
            _sprintf(acStack_16f,pcVar18);
            uVar24 = FUN_10005e464(&local_198,"[%s]",0);
            if (uVar24 != 0xffffffffffffffff) {
              std::string::replace((ulong)&local_198,uVar24,(char *)0x4);
            }
            if ((iVar9 != 0) &&
               (uVar24 = FUN_10005e464(&local_198,"%s",0), uVar24 != 0xffffffffffffffff)) {
              pppppppcVar4 = local_1c8;
              if (-1 < (long)local_1b8) {
                pppppppcVar4 = (char *******)&local_1c8;
              }
              std::string::replace((ulong)&local_198,uVar24,(char *)0x2,(ulong)pppppppcVar4);
            }
            goto LAB_10005e0c8;
          }
          goto LAB_10005e0d8;
        }
        if (uVar19 - uVar20 < 0xc) goto LAB_10005e138;
        uVar24 = uVar24 + 0xc;
        if (uVar24 <= uVar19) {
          unaff_x21 = *(ulonglong *)(lVar23 + uVar20);
          *(ulong *)(param_1 + 0x18) = uVar24;
          uVar20 = uVar24;
        }
        if (uVar20 + 4 <= uVar19) {
          unaff_x22 = (Item *)(ulong)*(uint *)(lVar23 + uVar20);
          *(ulong *)(param_1 + 0x18) = uVar20 + 4;
        }
        local_1c8 = (char *******)0x0;
        local_1c0 = 0;
        local_1b8 = 0;
        uVar24 = FUN_10005e2a0(param_1,&local_1c8);
        if ((uVar24 & 1) != 0) {
          uVar25 = *(ulonglong *)(lVar10 + 8);
          if (uVar25 == unaff_x21) {
            iVar7 = 0x1fc;
          }
          else {
            uVar24 = local_1c0;
            if (-1 < (long)local_1b8) {
              uVar24 = local_1b8 >> 0x38;
            }
            if (uVar24 == 0) {
              lVar10 = ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x21);
              if (lVar10 == 0) goto LAB_10005e128;
              std::string::assign((char *)&local_1c8);
            }
            iVar7 = 0x1fb;
          }
          CStringManager::GetString(iVar7);
          std::string::assign((char *)&local_198);
          Item::GetMoneyString(unaff_x22,extraout_w1);
          if ((long)local_1a0 < 0) {
            operator_delete(local_1b0);
          }
          uStack_1a8 = uStack_1d8;
          local_1b0 = local_1e0;
          local_1a0 = local_1d0;
          uVar24 = FUN_10005e464(&local_198,"[%s]",0);
          if (uVar24 != 0xffffffffffffffff) {
            pppppppsVar15 = local_1b0;
            if (-1 < (long)local_1a0) {
              pppppppsVar15 = (short *******)&local_1b0;
            }
            std::string::replace((ulong)&local_198,uVar24,(char *)0x4,(ulong)pppppppsVar15);
          }
          if ((uVar25 != unaff_x21) &&
             (uVar24 = FUN_10005e464(&local_198,"%s",0), uVar24 != 0xffffffffffffffff)) {
            pppppppcVar4 = local_1c8;
            if (-1 < (long)local_1b8) {
              pppppppcVar4 = (char *******)&local_1c8;
            }
            std::string::replace((ulong)&local_198,uVar24,(char *)0x2,(ulong)pppppppcVar4);
          }
          goto LAB_10005e0c8;
        }
LAB_10005e128:
        if ((long)local_1b8 < 0) {
          operator_delete(local_1c8);
        }
        goto LAB_10005e138;
      }
      if (iVar7 < 5) {
        if (iVar7 == 3) {
          local_1c8 = (char *******)0x0;
          local_1c0 = 0;
          local_1b8 = 0;
          lVar23 = FUN_10005c8dc(param_1,&local_1c8);
          uVar22 = *(ulong *)(lVar23 + 0x18);
          uVar24 = uVar22 + 4;
          uVar20 = *(ulong *)(lVar23 + 0x28);
          uVar19 = uVar24;
          if (uVar24 <= uVar20) {
            *(ulong *)(lVar23 + 0x18) = uVar24;
            uVar19 = uVar22 + 8;
            uVar22 = uVar24;
          }
          if (uVar19 <= uVar20) {
            *(ulong *)(lVar23 + 0x18) = uVar19;
            uVar22 = uVar19;
            uVar19 = uVar19 + 4;
          }
          if (uVar19 <= uVar20) {
            unaff_w23 = *(uint *)(*(long *)(lVar23 + 0x10) + uVar22);
            *(ulong *)(lVar23 + 0x18) = uVar19;
          }
          pppppppcVar4 = local_1c8;
          if (-1 < (long)local_1b8) {
            pppppppcVar4 = (char *******)&local_1c8;
          }
          pcVar18 = (char *)(lVar10 + 0x1d8);
          if (*(char *)(lVar10 + 0x1ef) < '\0') {
            pcVar18 = *(char **)pcVar18;
          }
          iVar9 = _strcmp((char *)pppppppcVar4,pcVar18);
          iVar7 = 0x45e;
          if (iVar9 == 0) {
            iVar7 = 0x45f;
          }
          CStringManager::GetString(iVar7);
          std::string::assign((char *)&local_198);
          if (unaff_w23 < 2) {
            pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
          }
          else {
            pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
          }
          _sprintf(acStack_16f,pcVar18);
          uVar24 = FUN_10005e464(&local_198,"[%s]",0);
          if (uVar24 != 0xffffffffffffffff) {
            std::string::replace((ulong)&local_198,uVar24,(char *)0x4);
          }
          if ((iVar9 != 0) &&
             (uVar24 = FUN_10005e464(&local_198,"%s",0), uVar24 != 0xffffffffffffffff)) {
            pppppppcVar4 = local_1c8;
            if (-1 < (long)local_1b8) {
              pppppppcVar4 = (char *******)&local_1c8;
            }
            std::string::replace((ulong)&local_198,uVar24,(char *)0x2,(ulong)pppppppcVar4);
          }
          goto LAB_10005e0c8;
        }
        if (iVar7 != 4) goto LAB_10005e0d8;
        local_1c8 = (char *******)0x0;
        local_1c0 = 0;
        local_1b8 = 0;
        if (uVar19 < uVar24 + 8) {
LAB_10005d678:
          local_198 = (undefined8 *******)0x0;
          bStack_181 = 0;
          uVar26 = 0;
          do {
            uVar19 = *(ulong *)(param_1 + 0x18);
            uVar24 = uVar19 + 2;
            uVar22 = *(ulong *)(param_1 + 0x28);
            if (uVar22 < uVar24) {
              uVar8 = 0;
              uVar24 = uVar19;
              if ((long)local_1b8 < 0) goto LAB_10005d6e8;
LAB_10005d6c0:
              local_1c8 = (char *******)((ulong)local_1c8 & 0xffffffffffffff00);
              local_1b8 = local_1b8 & 0xffffffffffffff;
            }
            else {
              uVar8 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar19);
              *(ulong *)(param_1 + 0x18) = uVar24;
              if (-1 < (long)local_1b8) goto LAB_10005d6c0;
LAB_10005d6e8:
              *(char *)local_1c8 = '\0';
              local_1c0 = 0;
              uVar24 = *(ulong *)(param_1 + 0x18);
              uVar22 = *(ulong *)(param_1 + 0x28);
            }
            if ((uVar8 != 0) && (uVar19 = (ulong)uVar8, uVar19 <= uVar22 - uVar24)) {
              if ((long)local_1b8 < 0) {
                *(char *)local_1c8 = '\0';
                local_1c0 = 0;
              }
              else {
                local_1c8 = (char *******)((ulong)local_1c8 & 0xffffffffffffff00);
                local_1b8 = local_1b8 & 0xffffffffffffff;
              }
              pvVar12 = operator_new__(uVar19);
              uVar24 = *(long *)(param_1 + 0x18) + uVar19;
              if (uVar24 <= *(ulong *)(param_1 + 0x28)) {
                _memcpy(pvVar12,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
                        uVar19);
                *(ulong *)(param_1 + 0x18) = uVar24;
              }
              std::string::append((char *)&local_1c8,(ulong)pvVar12);
              operator_delete__(pvVar12);
              uVar24 = *(ulong *)(param_1 + 0x18);
              uVar22 = *(ulong *)(param_1 + 0x28);
            }
            if (uVar24 + 4 <= uVar22) {
              *(ulong *)(param_1 + 0x18) = uVar24 + 4;
            }
            pppppppcVar4 = local_1c8;
            if (-1 < (long)local_1b8) {
              pppppppcVar4 = (char *******)&local_1c8;
            }
            if (*(char *)(lVar10 + 0x1ef) < '\0') {
              iVar7 = _strcmp((char *)pppppppcVar4,*(char **)(lVar10 + 0x1d8));
              if (iVar7 != 0) goto LAB_10005d7cc;
LAB_10005d848:
              CStringManager::GetString(0x463);
              std::string::assign((char *)&local_1b0);
            }
            else {
              iVar7 = _strcmp((char *)pppppppcVar4,(char *)(lVar10 + 0x1d8));
              if (iVar7 == 0) goto LAB_10005d848;
LAB_10005d7cc:
              CStringManager::GetString(0x462);
              std::string::assign((char *)&local_1b0);
              uVar24 = uStack_1a8;
              pppppppsVar15 = local_1b0;
              if (-1 < (long)local_1a0) {
                uVar24 = local_1a0 >> 0x38;
                pppppppsVar15 = (short *******)&local_1b0;
              }
              if (1 < (long)uVar24) {
                psVar1 = (short *)((long)pppppppsVar15 + uVar24);
                pppppppsVar13 = pppppppsVar15;
                while (psVar14 = _memchr(pppppppsVar13,0x25,uVar24 - 1), psVar14 != (short *)0x0) {
                  if (*psVar14 == 0x7325) {
                    if ((psVar14 != psVar1) &&
                       ((long)psVar14 - (long)pppppppsVar15 != 0xffffffffffffffff)) {
                      pppppppcVar4 = local_1c8;
                      if (-1 < (long)local_1b8) {
                        pppppppcVar4 = (char *******)&local_1c8;
                      }
                      std::string::replace
                                ((ulong)&local_1b0,(long)psVar14 - (long)pppppppsVar15,(char *)0x2,
                                 (ulong)pppppppcVar4);
                    }
                    break;
                  }
                  pppppppsVar13 = (short *******)((long)psVar14 + 1);
                  uVar24 = (long)psVar1 - (long)pppppppsVar13;
                  if ((long)uVar24 < 2) break;
                }
              }
            }
            uVar8 = _sprintf(acStack_16f,"%d");
            pppppppsVar15 = (short *******)(ulong)uVar8;
            uVar24 = uStack_1a8;
            pppppppsVar13 = local_1b0;
            if (-1 < (long)local_1a0) {
              uVar24 = local_1a0 >> 0x38;
              pppppppsVar13 = (short *******)&local_1b0;
            }
            if (1 < (long)uVar24) {
              pppppppsVar2 = (short *******)((long)pppppppsVar13 + uVar24);
              pppppppsVar15 = pppppppsVar13;
              while (pppppppsVar15 = _memchr(pppppppsVar15,0x25,uVar24 - 1),
                    pppppppsVar15 != (short *******)0x0) {
                if (*(short *)pppppppsVar15 == 0x6425) {
                  if ((pppppppsVar15 != pppppppsVar2) &&
                     ((long)pppppppsVar15 - (long)pppppppsVar13 != 0xffffffffffffffff)) {
                    pppppppsVar15 =
                         (short *******)
                         std::string::replace
                                   ((ulong)&local_1b0,(long)pppppppsVar15 - (long)pppppppsVar13,
                                    (char *)0x2);
                  }
                  break;
                }
                pppppppsVar15 = (short *******)((long)pppppppsVar15 + 1);
                uVar24 = (long)pppppppsVar2 - (long)pppppppsVar15;
                if ((long)uVar24 < 2) break;
              }
            }
            bVar6 = bStack_181;
            pppppppuVar5 = local_198;
            if (uVar26 == 0) {
              std::string::operator=((string *)&local_198,(string *)&local_1b0);
            }
            else {
              sVar3 = CONCAT17(uStack_189,local_190);
              if (-1 < (char)bStack_181) {
                sVar3 = (ulong)bStack_181;
              }
              uVar24 = sVar3 + 1;
              if (0x7ffffffffffffff6 < uVar24) {
                    /* WARNING: Subroutine does not return */
                FUN_100009bf0(pppppppsVar15);
              }
              if (uVar24 < 0x17) {
                local_1d0 = CONCAT17((char)uVar24,(undefined7)local_1d0);
                pppppppsVar15 = (short *******)&local_1e0;
              }
              else {
                uVar22 = (uVar24 & 0x7ffffffffffffff8) + 8;
                uVar19 = 0x19;
                if (uVar22 != 0x18) {
                  uVar19 = uVar22;
                }
                pppppppsVar15 = operator_new(uVar19);
                local_1d0 = uVar19 | 0x8000000000000000;
                local_1e0 = pppppppsVar15;
                uStack_1d8 = uVar24;
              }
              if (-1 < (char)bVar6) {
                pppppppuVar5 = &local_198;
              }
              _memmove(pppppppsVar15,pppppppuVar5,sVar3);
              *(undefined2 *)((long)pppppppsVar15 + sVar3) = 10;
              pppppppsVar15 = local_1b0;
              if (-1 < (long)local_1a0) {
                pppppppsVar15 = (short *******)&local_1b0;
              }
              puVar16 = (undefined8 *)std::string::append((char *)&local_1e0,(ulong)pppppppsVar15);
              pppppppuVar5 = (undefined8 *******)*puVar16;
              local_180 = (undefined7)puVar16[1];
              uStack_179 = (undefined1)*(undefined8 *)((long)puVar16 + 0xf);
              uStack_178 = (undefined7)((ulong)*(undefined8 *)((long)puVar16 + 0xf) >> 8);
              bVar6 = *(byte *)((long)puVar16 + 0x17);
              puVar16[1] = 0;
              puVar16[2] = 0;
              *puVar16 = 0;
              if ((char)bStack_181 < '\0') {
                operator_delete(local_198);
              }
              local_190 = local_180;
              uStack_189 = uStack_179;
              local_188 = uStack_178;
              local_198 = pppppppuVar5;
              bStack_181 = bVar6;
              if ((long)local_1d0 < 0) {
                operator_delete(local_1e0);
              }
            }
            uVar26 = uVar26 + 1;
          } while (uVar26 != unaff_w24);
        }
        else {
          unaff_w24 = *(uint *)(lVar23 + uVar20);
          *(ulong *)(param_1 + 0x18) = uVar24 + 8;
          local_198 = (undefined8 *******)0x0;
          bStack_181 = 0;
          if (unaff_w24 != 0) goto LAB_10005d678;
        }
        lVar23 = FUN_10005c8dc(param_1,&local_1c8);
        uVar22 = *(ulong *)(lVar23 + 0x18);
        uVar24 = uVar22 + 4;
        uVar20 = *(ulong *)(lVar23 + 0x28);
        uVar19 = uVar24;
        if (uVar24 <= uVar20) {
          *(ulong *)(lVar23 + 0x18) = uVar24;
          uVar19 = uVar22 + 8;
          uVar22 = uVar24;
        }
        if (uVar19 <= uVar20) {
          *(ulong *)(lVar23 + 0x18) = uVar19;
          uVar22 = uVar19;
          uVar19 = uVar19 + 4;
        }
        if (uVar19 <= uVar20) {
          unaff_w24 = *(uint *)(*(long *)(lVar23 + 0x10) + uVar22);
          *(ulong *)(lVar23 + 0x18) = uVar19;
        }
        pppppppcVar4 = local_1c8;
        if (-1 < (long)local_1b8) {
          pppppppcVar4 = (char *******)&local_1c8;
        }
        pcVar18 = (char *)(lVar10 + 0x1d8);
        if (*(char *)(lVar10 + 0x1ef) < '\0') {
          pcVar18 = *(char **)pcVar18;
        }
        iVar9 = _strcmp((char *)pppppppcVar4,pcVar18);
        iVar7 = 0x464;
        if (iVar9 == 0) {
          iVar7 = 0x465;
        }
        CStringManager::GetString(iVar7);
        std::string::assign((char *)&local_1b0);
        if (unaff_w24 < 2) {
          pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
        }
        else {
          pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
        }
        _sprintf(acStack_16f,pcVar18);
        uVar24 = FUN_10005e464(&local_1b0,"[%s]",0);
        if (uVar24 != 0xffffffffffffffff) {
          std::string::replace((ulong)&local_1b0,uVar24,(char *)0x4);
        }
        if ((iVar9 != 0) &&
           (uVar24 = FUN_10005e464(&local_1b0,"%s",0), uVar24 != 0xffffffffffffffff)) {
          pppppppcVar4 = local_1c8;
          if (-1 < (long)local_1b8) {
            pppppppcVar4 = (char *******)&local_1c8;
          }
          std::string::replace((ulong)&local_1b0,uVar24,(char *)0x2,(ulong)pppppppcVar4);
        }
        FUN_10005e524(&local_1e0,&local_198,"\n");
        pppppppsVar15 = local_1b0;
        if (-1 < (long)local_1a0) {
          pppppppsVar15 = (short *******)&local_1b0;
        }
        plVar17 = (long *)std::string::append((char *)&local_1e0,(ulong)pppppppsVar15);
        pppppppuVar5 = (undefined8 *******)*plVar17;
        local_180 = (undefined7)plVar17[1];
        uStack_179 = (undefined1)*(undefined8 *)((long)plVar17 + 0xf);
        uStack_178 = (undefined7)((ulong)*(undefined8 *)((long)plVar17 + 0xf) >> 8);
        bVar6 = *(byte *)((long)plVar17 + 0x17);
        plVar17[1] = 0;
        plVar17[2] = 0;
        *plVar17 = 0;
        if ((char)bStack_181 < '\0') {
          operator_delete(local_198);
        }
        local_190 = local_180;
        uStack_189 = uStack_179;
        local_188 = uStack_178;
        local_198 = pppppppuVar5;
        bStack_181 = bVar6;
        if ((long)local_1d0 < 0) {
          operator_delete(local_1e0);
        }
        goto LAB_10005e0c8;
      }
      if (iVar7 == 5) {
        uVar22 = uVar24 + 8;
        uVar21 = uVar22;
        if (uVar22 <= uVar19) {
          *(ulong *)(param_1 + 0x18) = uVar22;
          uVar21 = uVar24 + 0xc;
          uVar20 = uVar22;
        }
        uVar24 = uVar21;
        if (uVar21 <= uVar19) {
          *(ulong *)(param_1 + 0x18) = uVar21;
          uVar24 = uVar21 + 4;
          uVar20 = uVar21;
        }
        if (uVar24 <= uVar19) {
          unaff_x22 = (Item *)(ulong)*(uint *)(lVar23 + uVar20);
          *(ulong *)(param_1 + 0x18) = uVar24;
        }
        CStringManager::GetString(0x466);
        std::string::assign((char *)&local_198);
        if ((uint)unaff_x22 < 2) {
          pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
        }
        else {
          pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
        }
        _sprintf(acStack_16f,pcVar18);
        uVar24 = FUN_10005e464(&local_198,"[%s]",0);
        if (uVar24 != 0xffffffffffffffff) {
          std::string::replace((ulong)&local_198,uVar24,(char *)0x4);
        }
      }
      else if (iVar7 == 6) {
        CStringManager::GetString(0x54c);
        std::string::assign((char *)&local_198);
        if (*(long *)PTR_s_instance_100f7db78 != 0) {
          pppppppuVar5 = local_198;
          if (-1 < (char)bStack_181) {
            pppppppuVar5 = &local_198;
          }
          IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",pppppppuVar5,0,0xffffffff);
        }
        uVar24 = *(long *)(param_1 + 0x18) + 1;
        if (uVar24 <= *(ulong *)(param_1 + 0x28)) {
          bVar6 = *(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          unaff_w24 = (uint)bVar6;
          *(ulong *)(param_1 + 0x18) = uVar24;
          if (bVar6 == 0) goto LAB_10005e138;
        }
        do {
          uVar22 = *(ulong *)(param_1 + 0x18);
          uVar24 = uVar22 + 4;
          uVar19 = *(ulong *)(param_1 + 0x28);
          if (uVar24 <= uVar19) {
            *(ulong *)(param_1 + 0x18) = uVar24;
            uVar20 = uVar22 + 8;
            uVar22 = uVar24;
            uVar24 = uVar20;
          }
          uVar20 = uVar24;
          if (uVar24 <= uVar19) {
            *(ulong *)(param_1 + 0x18) = uVar24;
            uVar20 = uVar24 + 4;
            uVar22 = uVar24;
          }
          if (uVar20 <= uVar19) {
            unaff_w28 = *(uint *)(*(long *)(param_1 + 0x10) + uVar22);
            *(ulong *)(param_1 + 0x18) = uVar20;
          }
          if (unaff_w28 < 2) {
            pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13";
          }
          else {
            pcVar18 = "\x12item=%u,prefix=%u\x13\x12itemid=%u,prefixid=%u\x13\x12/item\x13 x %d";
          }
          _sprintf(acStack_16f,pcVar18);
          CStringManager::GetString(0x54d);
          std::string::assign((char *)&local_198);
          uVar24 = CONCAT17(uStack_189,local_190);
          pppppppuVar5 = local_198;
          if (-1 < (char)bStack_181) {
            uVar24 = (ulong)bStack_181;
            pppppppuVar5 = &local_198;
          }
          if (1 < (long)uVar24) {
            psVar1 = (short *)((long)pppppppuVar5 + uVar24);
            pppppppuVar11 = pppppppuVar5;
            while (psVar14 = _memchr(pppppppuVar11,0x25,uVar24 - 1), psVar14 != (short *)0x0) {
              if (*psVar14 == 0x7325) {
                if ((psVar14 != psVar1) &&
                   ((long)psVar14 - (long)pppppppuVar5 != 0xffffffffffffffff)) {
                  std::string::replace
                            ((ulong)&local_198,(long)psVar14 - (long)pppppppuVar5,(char *)0x2);
                }
                break;
              }
              pppppppuVar11 = (undefined8 *******)((long)psVar14 + 1);
              uVar24 = (long)psVar1 - (long)pppppppuVar11;
              if ((long)uVar24 < 2) break;
            }
          }
          if (*(long *)PTR_s_instance_100f7db78 != 0) {
            pppppppuVar5 = local_198;
            if (-1 < (char)bStack_181) {
              pppppppuVar5 = &local_198;
            }
            IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",pppppppuVar5,0,0xffffffff)
            ;
          }
          unaff_w24 = unaff_w24 - 1;
        } while ((unaff_w24 & 0xff) != 0);
        goto LAB_10005e138;
      }
    }
LAB_10005e0d8:
    if (*(long *)PTR_s_instance_100f7db78 != 0) {
      pppppppuVar5 = local_198;
      if (-1 < (char)bStack_181) {
        pppppppuVar5 = &local_198;
      }
      IGM::ReceiveMsg(*(long *)PTR_s_instance_100f7db78,9,0,"",0,"",pppppppuVar5,0,0xffffffff);
    }
  }
LAB_10005e138:
  if ((long)local_1a0 < 0) {
    operator_delete(local_1b0);
  }
  if ((char)bStack_181 < '\0') {
    operator_delete(local_198);
  }
LAB_10005e148:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
