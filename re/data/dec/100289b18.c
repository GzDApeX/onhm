// ==== LoadSearchInfo @ 100289b18 ====

/* DlgPVPTopList::LoadSearchInfo(INetPacket&) */

void __thiscall DlgPVPTopList::LoadSearchInfo(DlgPVPTopList *this,INetPacket *param_1)

{
  size_t sVar1;
  size_t sVar2;
  string *psVar3;
  DlgPVPTopList *pDVar4;
  uint uVar5;
  DlgPVPTopList DVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  ulong uVar10;
  CallbackFuncBase *pCVar11;
  ulong uVar12;
  ulong uVar13;
  ulong uVar14;
  byte unaff_w22;
  undefined8 local_78;
  string *local_70;
  size_t local_68;
  ulong local_60;
  undefined2 local_58;
  undefined4 local_54;
  undefined2 local_50;
  undefined4 local_4c;
  undefined8 local_48;
  
  iVar8 = (**(code **)(*(long *)this + 0xa0))();
  if (iVar8 == 0) {
    return;
  }
  uVar14 = *(ulong *)(param_1 + 0x18);
  uVar10 = uVar14 + 1;
  uVar12 = *(ulong *)(param_1 + 0x28);
  if (uVar12 < uVar10) {
    uVar13 = uVar10;
    if (uVar12 < uVar10) goto LAB_100289b94;
LAB_100289b6c:
    iVar8 = (int)*(char *)(*(long *)(param_1 + 0x10) + uVar14);
    *(ulong *)(param_1 + 0x18) = uVar13;
  }
  else {
    unaff_w22 = *(byte *)(*(long *)(param_1 + 0x10) + uVar14);
    *(ulong *)(param_1 + 0x18) = uVar10;
    uVar13 = uVar14 + 2;
    uVar14 = uVar10;
    if (uVar13 <= uVar12) goto LAB_100289b6c;
LAB_100289b94:
    iVar8 = 0;
  }
  *(undefined8 *)(this + 0x2f8) = 0;
  std::string::assign((char *)(this + 0x300));
  *(undefined2 *)(this + 0x318) = 0xff00;
  *(undefined4 *)(this + 0x31c) = 0;
  *(undefined2 *)(this + 800) = 0;
  *(undefined8 *)(this + 0x32c) = 0;
  *(undefined8 *)(this + 0x324) = 0;
  *(undefined4 *)(this + 0x334) = 0;
  std::string::assign((char *)(this + 0x338));
  *(undefined2 *)(this + 0x350) = 0xff00;
  *(undefined4 *)(this + 0x354) = 0;
  *(undefined2 *)(this + 0x358) = 0;
  *(undefined8 *)(this + 0x35c) = 0;
  *(undefined4 *)(this + 0x364) = 0;
  local_70 = (string *)0x0;
  local_68 = 0;
  local_60 = 0;
  if (0 < iVar8) {
    do {
      FUN_100175c28(&local_78,param_1);
      sVar1 = local_68;
      if (-1 < (long)local_60) {
        sVar1 = local_60 >> 0x38;
      }
      DVar6 = this[0x2f7];
      sVar2 = *(size_t *)(this + 0x2e8);
      if (-1 < (char)DVar6) {
        sVar2 = (ulong)(byte)DVar6;
      }
      if (sVar1 == sVar2) {
        psVar3 = local_70;
        if (-1 < (long)local_60) {
          psVar3 = (string *)&local_70;
        }
        pDVar4 = *(DlgPVPTopList **)(this + 0x2e0);
        if (-1 < (char)DVar6) {
          pDVar4 = this + 0x2e0;
        }
        iVar9 = _memcmp(psVar3,pDVar4,sVar1);
        if (iVar9 == 0) {
          if (local_58._1_1_ == '\x02') {
            *(undefined8 *)(this + 0x330) = local_78;
            std::string::operator=((string *)(this + 0x338),(string *)&local_70);
            *(undefined2 *)(this + 0x350) = local_58;
            *(undefined4 *)(this + 0x354) = local_54;
            *(undefined2 *)(this + 0x358) = local_50;
            *(undefined4 *)(this + 0x35c) = local_4c;
            *(undefined8 *)(this + 0x360) = local_48;
          }
          else if (local_58._1_1_ == '\0') {
            *(undefined8 *)(this + 0x2f8) = local_78;
            std::string::operator=((string *)(this + 0x300),(string *)&local_70);
            *(undefined2 *)(this + 0x318) = local_58;
            *(undefined4 *)(this + 0x31c) = local_54;
            *(undefined2 *)(this + 800) = local_50;
            *(undefined4 *)(this + 0x324) = local_4c;
            *(undefined8 *)(this + 0x328) = local_48;
          }
        }
      }
      iVar8 = iVar8 + -1;
    } while (iVar8 != 0);
  }
  puVar7 = PTR_s_instance_100f7dbe8;
  if ((unaff_w22 & 1) != 0) {
    if (*(int *)(this + 600) == 2) {
      if (*(long *)(this + 0x330) == 0) goto LAB_100289dd4;
      uVar5 = *(uint *)(this + 0x354);
    }
    else {
      if ((*(int *)(this + 600) != 0) || (*(long *)(this + 0x2f8) == 0)) goto LAB_100289dd4;
      uVar5 = *(uint *)(this + 0x31c);
    }
    if (-1 < (int)uVar5) {
      iVar8 = 0;
      if (6 < uVar5) {
        iVar8 = uVar5 - 7;
      }
      uVar10 = UIWaitMgr::IsWaiting(*(UIWaitMgr **)PTR_s_instance_100f7dbe8);
      if ((uVar10 & 1) == 0) {
        pCVar11 = operator_new(0x28);
        *(undefined ***)pCVar11 = &PTR_FUN_100e881a0;
        *(code **)(pCVar11 + 8) = CallbackPVPListOverTime;
        *(undefined8 *)(pCVar11 + 0x10) = 0;
        *(DlgPVPTopList **)(pCVar11 + 0x18) = this;
        *(undefined4 *)(pCVar11 + 0x20) = 0;
        UIWaitMgr::StartWait
                  (*(UIWaitMgr **)puVar7,(long)this,20000,"",(character *)0x0,
                   (CallbackFuncBase *)0x0,pCVar11,(CallbackFuncBase *)0x0,true);
      }
      CGameSession::SendArenaGetTopPlayerData
                (*(CGameSession **)PTR_s_instance_100f7da70,*(int *)(this + 600),iVar8,0x14);
    }
  }
LAB_100289dd4:
  if ((long)local_60 < 0) {
    operator_delete(local_70);
  }
  return;
}
