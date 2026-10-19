// ==== HandleMailPacket @ 10015ec34 ====

/* MailSystem::HandleMailPacket(INetPacket&) */

void MailSystem::HandleMailPacket(INetPacket *param_1)

{
  bool bVar1;
  int iVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  CTableCache *pCVar6;
  MailSystem *pMVar7;
  DlgHUD *this;
  char *pcVar8;
  undefined8 uVar9;
  uint uVar10;
  ulong in_x1;
  ulong uVar11;
  uint in_w2;
  ulong uVar12;
  ulong uVar13;
  ulong uVar14;
  ulong uVar15;
  ulong uVar16;
  INetPacket *pIVar17;
  uint unaff_w22;
  ulong unaff_x23;
  long lVar18;
  int unaff_w26;
  undefined8 unaff_x27;
  Item aIStack_3d8 [256];
  ItemPrototype aIStack_2d8 [392];
  void *local_150;
  char local_139;
  void *local_128;
  char local_111;
  void *local_e8;
  char local_d1;
  void *local_c0;
  char local_a9;
  void *local_a8;
  void *local_a0;
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar16 = *(ulong *)(in_x1 + 0x18);
  uVar13 = uVar16 + 4;
  uVar14 = *(ulong *)(in_x1 + 0x28);
  if (uVar14 < uVar13) {
    bVar1 = uVar14 < uVar13;
    uVar12 = uVar13;
    uVar13 = uVar16;
    if (bVar1) {
LAB_10015eca4:
      FUN_10015f6f4(param_1 + 0x508);
      puVar3 = PTR_s_instance_100f7da60;
      if (0 < *(int *)(param_1 + 0x560)) {
        lVar18 = 0;
        pIVar17 = param_1 + 0x5e0;
        do {
          uVar14 = *(ulong *)(in_x1 + 0x18);
          uVar13 = uVar14 + 4;
          uVar16 = *(ulong *)(in_x1 + 0x28);
          if (uVar13 <= uVar16) {
            unaff_w26 = *(int *)(*(long *)(in_x1 + 0x10) + uVar14);
            *(ulong *)(in_x1 + 0x18) = uVar13;
            uVar14 = uVar13;
          }
          if (unaff_w26 == 0) {
            uVar13 = uVar14 + 4;
            if (uVar13 <= uVar16) {
              unaff_x23 = (ulong)*(uint *)(*(long *)(in_x1 + 0x10) + uVar14);
              *(ulong *)(in_x1 + 0x18) = uVar13;
              uVar12 = uVar14 + 8;
              uVar14 = uVar13;
              uVar13 = uVar12;
            }
            if (uVar13 <= uVar16) {
              unaff_w22 = *(uint *)(*(long *)(in_x1 + 0x10) + uVar14);
              *(ulong *)(in_x1 + 0x18) = uVar13;
            }
            ItemPrototype::ItemPrototype(aIStack_2d8);
            pCVar6 = DatabaseMgr::GetTable<ItemPrototype>(*(DatabaseMgr **)puVar3);
            iVar4 = (**(code **)(*(long *)pCVar6 + 0x18))(pCVar6,unaff_x23,aIStack_2d8);
            if (iVar4 != 0) {
              Item::Item(aIStack_3d8);
              Item::LoadFromItemProto((Item *)pIVar17,aIStack_2d8);
              Object::SetU32Value((Object *)pIVar17,3,unaff_w22);
              *(undefined8 *)(pIVar17 + 8) = 0;
              Item::~Item(aIStack_3d8);
            }
            if (local_a8 != (void *)0x0) {
              local_a0 = local_a8;
              operator_delete(local_a8);
            }
            if (local_a9 < '\0') {
              operator_delete(local_c0);
            }
            if (local_d1 < '\0') {
              operator_delete(local_e8);
            }
            if (local_111 < '\0') {
              operator_delete(local_128);
            }
            if (local_139 < '\0') {
              operator_delete(local_150);
            }
          }
          else if (unaff_w26 == 1) {
            if (uVar14 + 8 <= uVar16) {
              unaff_x27 = *(undefined8 *)(*(long *)(in_x1 + 0x10) + uVar14);
              *(ulong *)(in_x1 + 0x18) = uVar14 + 8;
            }
            (**(code **)(*(long *)pIVar17 + 0x18))(pIVar17);
            *(undefined8 *)(pIVar17 + 8) = unaff_x27;
          }
          lVar18 = lVar18 + 1;
          pIVar17 = pIVar17 + 0x100;
        } while (lVar18 < *(int *)(param_1 + 0x560));
      }
      uVar13 = (ulong)*(uint *)param_1;
      if (0 < (int)*(uint *)param_1) {
        pIVar17 = param_1;
        do {
          if (*(int *)(pIVar17 + 8) == *(int *)(param_1 + 0x508)) {
            *(undefined4 *)(pIVar17 + 0x40) = 1;
            break;
          }
          uVar13 = uVar13 - 1;
          pIVar17 = pIVar17 + 0x40;
        } while (uVar13 != 0);
      }
      ObjectMgr::ActivateStaticObjectType(*(ObjectMgr **)PTR_s_instance_100f7dbe0,8);
      DlgMailRead::SetMailContent
                (*(DlgMailRead **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0),
                 (MailContent *)(param_1 + 0x508),(Item *)(param_1 + 0x5e0));
    }
    else {
LAB_10015ec90:
      iVar4 = *(int *)(*(long *)(in_x1 + 0x10) + uVar13);
      *(ulong *)(in_x1 + 0x18) = uVar12;
      if (iVar4 != 0x1000) goto LAB_10015eca4;
    }
LAB_10015efa0:
    if ((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (this = *(DlgHUD **)(*(long *)PTR_s_instance_100f7db78 + 0x240), this != (DlgHUD *)0x0)) {
      DlgHUD::NotifyNewLetter(this);
    }
    ObjectMgr::ActivateStaticObjectType(*(ObjectMgr **)PTR_s_instance_100f7dbe0,8);
  }
  else {
    lVar18 = *(long *)(in_x1 + 0x10);
    iVar4 = *(int *)(lVar18 + uVar16);
    *(ulong *)(in_x1 + 0x18) = uVar13;
    if (iVar4 < 5) {
      if (iVar4 == 0) {
LAB_10015ef54:
        if (uVar14 < uVar16 + 8) {
          iVar5 = *(int *)(param_1 + 4);
        }
        else {
          iVar5 = *(int *)(lVar18 + uVar13);
          *(int *)(param_1 + 4) = iVar5;
          *(long *)(in_x1 + 0x18) = *(long *)(in_x1 + 0x18) + 4;
        }
        iVar2 = iVar5;
        if (0x13 < iVar5) {
          iVar2 = 0x14;
        }
        *(int *)param_1 = iVar2;
        puVar3 = PTR_m_curLang_100f7d578;
        if (0 < iVar5) {
          lVar18 = 0;
          pIVar17 = param_1 + 0x10;
          do {
            FUN_10015f470(pIVar17 + -8);
            iVar5 = *(int *)(pIVar17 + -4);
            if (iVar5 < 6) {
              if (2 < iVar5) {
                if (iVar5 == 3) {
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x1ff,aIStack_2d8,*(undefined4 *)puVar3);
                }
                else {
                  if (iVar5 != 4) goto LAB_10015f054;
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x200,aIStack_2d8,*(undefined4 *)puVar3);
                }
                goto LAB_10015f18c;
              }
              if (iVar5 == 1) {
                uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                   (0x1f7,aIStack_2d8,*(undefined4 *)puVar3);
                goto LAB_10015f18c;
              }
              if (iVar5 == 2) {
                uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                   (0x1fe,aIStack_2d8,*(undefined4 *)puVar3);
                goto LAB_10015f18c;
              }
            }
            else {
              if (iVar5 < 8) {
                if (iVar5 == 6) {
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x1ff,aIStack_2d8,*(undefined4 *)puVar3);
                }
                else {
                  if (iVar5 != 7) goto LAB_10015f054;
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x1ff,aIStack_2d8,*(undefined4 *)puVar3);
                }
LAB_10015f18c:
                if ((uVar13 & 1) == 0) goto LAB_10015f054;
              }
              else {
                if (iVar5 == 8) {
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x1ff,aIStack_2d8,*(undefined4 *)puVar3);
                  goto LAB_10015f18c;
                }
                if (iVar5 == 9) {
                  uVar13 = CDbStringMgr<String_Mail>::GetUtf8String
                                     (0x1ff,aIStack_2d8,*(undefined4 *)puVar3);
                  goto LAB_10015f18c;
                }
                if ((iVar5 != 10) ||
                   (iVar5 = CDbStringMgr<String_Mail>::GetUtf8String
                                      (0x1ff,aIStack_2d8,*(undefined4 *)puVar3), iVar5 == 0))
                goto LAB_10015f054;
              }
              std::string::assign((char *)pIVar17);
            }
LAB_10015f054:
            lVar18 = lVar18 + 1;
            pIVar17 = pIVar17 + 0x40;
          } while (lVar18 < *(int *)param_1);
        }
        if (iVar4 == 0) {
          ObjectMgr::ActivateStaticObjectType(*(ObjectMgr **)PTR_s_instance_100f7dbe0,8);
          DlgMailBox::SetMailListInfo
                    (*(DlgMailBox **)(*(long *)PTR_s_instance_100f7db78 + 0x4b8),*(int *)param_1);
        }
        goto LAB_10015efa0;
      }
      if (iVar4 == 1) {
        uVar12 = uVar16 + 8;
        unaff_w22 = 1;
        if (uVar12 <= uVar14) goto LAB_10015ec90;
        goto LAB_10015eca4;
      }
      if (iVar4 != 2) goto LAB_10015efd0;
      if (uVar14 < uVar16 + 8) {
        ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
LAB_10015ef3c:
        iVar4 = 0x2d2;
LAB_10015f3ac:
        pcVar8 = (char *)CStringManager::GetString(iVar4);
      }
      else {
        iVar4 = *(int *)(lVar18 + uVar13);
        *(ulong *)(in_x1 + 0x18) = uVar16 + 8;
        pMVar7 = (MailSystem *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
        if (iVar4 < 0x5007) {
          if (iVar4 == 0) {
            SendGetMailListRequest(pMVar7,false);
            uVar9 = CStringManager::GetString(0x2d1);
            if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
              Hero::ReportError(uVar9,0xff00ffff,0,0);
              return;
            }
            goto LAB_10015f440;
          }
          if (iVar4 != 0x5003) goto LAB_10015ef3c;
          iVar4 = 0x2d3;
          goto LAB_10015f3ac;
        }
        if (iVar4 != 0x5007) {
          if (iVar4 == 0x500f) {
            iVar4 = 0x8c3;
          }
          else {
            if (iVar4 != 0x6010) goto LAB_10015ef3c;
            iVar4 = 0x306;
          }
          goto LAB_10015f3ac;
        }
        pcVar8 = (char *)GetErrorMessage(0x5007);
      }
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
        Hero::ReportError(pcVar8,0);
        return;
      }
      goto LAB_10015f440;
    }
    if (iVar4 < 7) {
      if (iVar4 != 5) {
        if (iVar4 == 6) {
          if ((uVar14 < uVar16 + 8) ||
             (iVar4 = *(int *)(lVar18 + uVar13), *(ulong *)(in_x1 + 0x18) = uVar16 + 8, iVar4 == 0))
          {
            pMVar7 = (MailSystem *)
                     (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0) + 0x88))
                               (*(long **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0),0,1);
            SendGetMailListRequest(pMVar7,false);
          }
          ObjectMgr::ActivateStaticObjectType(*(ObjectMgr **)PTR_s_instance_100f7dbe0,8);
          goto LAB_10015efa0;
        }
        goto LAB_10015efd0;
      }
      uVar12 = uVar16 + 8;
      if (uVar12 <= uVar14) {
        iVar4 = *(int *)(lVar18 + uVar13);
        *(ulong *)(in_x1 + 0x18) = uVar12;
        if (iVar4 == 0x6001) {
          ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
          iVar4 = 0x195;
          goto LAB_10015f3ac;
        }
        if (iVar4 != 0) goto LAB_10015efd0;
        uVar13 = uVar12;
        uVar12 = uVar16 + 0xc;
      }
      if (uVar14 < uVar12) {
        bVar1 = uVar14 < uVar12;
        uVar11 = in_x1;
        uVar16 = uVar12;
        uVar15 = uVar12;
        uVar12 = uVar13;
        if (bVar1) goto LAB_10015f264;
LAB_10015f1f4:
        uVar10 = (uint)uVar11;
        in_w2 = *(uint *)(lVar18 + uVar12);
        *(ulong *)(in_x1 + 0x18) = uVar15;
        uVar16 = uVar15 + 4;
      }
      else {
        uVar11 = (ulong)*(uint *)(lVar18 + uVar13);
        *(ulong *)(in_x1 + 0x18) = uVar12;
        uVar16 = uVar12 + 4;
        uVar15 = uVar16;
        if (uVar16 <= uVar14) goto LAB_10015f1f4;
LAB_10015f264:
        uVar15 = uVar12;
        uVar10 = (uint)uVar11;
      }
      if (uVar16 <= uVar14) {
        param_1 = (INetPacket *)(ulong)*(uint *)(lVar18 + uVar15);
        *(ulong *)(in_x1 + 0x18) = uVar16;
      }
      iVar4 = (int)param_1;
      pMVar7 = (MailSystem *)
               DlgMailAttach::RemoveAttach
                         (*(DlgMailAttach **)(*(long *)PTR_s_instance_100f7db78 + 0x4d8),uVar10,
                          in_w2);
LAB_10015f2e0:
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
        SendReceiveMailRequest(pMVar7,iVar4);
        return;
      }
      goto LAB_10015f440;
    }
    if (iVar4 == 7) {
      uVar12 = uVar16 + 8;
      uVar11 = uVar12;
      uVar15 = uVar13;
      if (uVar12 <= uVar14) {
        iVar4 = *(int *)(lVar18 + uVar13);
        *(ulong *)(in_x1 + 0x18) = uVar12;
        uVar13 = (ulong)(iVar4 == 0);
        uVar11 = uVar16 + 0xc;
        uVar15 = uVar12;
      }
      if (uVar11 <= uVar14) {
        param_1 = (INetPacket *)(ulong)*(uint *)(lVar18 + uVar15);
        *(ulong *)(in_x1 + 0x18) = uVar11;
      }
      iVar4 = (int)param_1;
      if ((uVar13 & 1) != 0) {
        pMVar7 = (MailSystem *)
                 DlgMailRead::SetMoney
                           (*(DlgMailRead **)(*(long *)PTR_s_instance_100f7db78 + 0x4c0),0,3);
        pMVar7 = (MailSystem *)SendGetMailListRequest(pMVar7,false);
        goto LAB_10015f2e0;
      }
    }
    else if (iVar4 == 8) goto LAB_10015ef54;
  }
LAB_10015efd0:
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
LAB_10015f440:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
