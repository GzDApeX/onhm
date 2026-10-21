// ==== MessageInputCallback @ 100315d40 ====

/* DlgTrade::MessageInputCallback(void*) */

void __thiscall DlgTrade::MessageInputCallback(DlgTrade *this,void *param_1)

{
  ulong uVar1;
  ulong uVar2;
  uint uVar3;
  undefined *puVar4;
  int iVar5;
  uint uVar6;
  size_t sVar7;
  char *******pppppppcVar8;
  long lVar9;
  long lVar10;
  char *pcVar11;
  Hero *pHVar12;
  uint uVar13;
  char ******local_58;
  size_t local_50;
  undefined8 local_48;
  
  if (param_1 == (void *)0x0) {
    return;
  }
  sVar7 = _strlen(param_1);
  if (0x7ffffffffffffff6 < sVar7) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar7 < 0x17) {
    local_48 = CONCAT17((char)sVar7,(undefined7)local_48);
    pppppppcVar8 = &local_58;
  }
  else {
    uVar1 = (sVar7 & 0x7ffffffffffffff8) + 8;
    uVar2 = 0x19;
    if (uVar1 != 0x18) {
      uVar2 = uVar1;
    }
    pppppppcVar8 = operator_new(uVar2);
    local_48 = uVar2 | 0x8000000000000000;
    local_58 = (char ******)pppppppcVar8;
    local_50 = sVar7;
  }
  _memcpy(pppppppcVar8,param_1,sVar7);
  puVar4 = PTR_s_instance_100f7dbe0;
  *(undefined1 *)((long)pppppppcVar8 + sVar7) = 0;
  lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
  if (((*(byte *)(lVar9 + 0x89d8) & 1) == 0) && ((*(byte *)(lVar10 + 0x8990) & 1) == 0)) {
    uVar13 = (uint)(char)local_48._7_1_;
    if ((long)local_48 < 0) {
      if (local_50 == 0) goto LAB_100315fc0;
      iVar5 = _atoi((char *)local_58);
    }
    else {
      if (local_48._7_1_ == '\0') {
        return;
      }
      iVar5 = _atoi((char *)&local_58);
    }
    if (-1 < iVar5) {
      pHVar12 = (Hero *)ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      uVar6 = Hero::GetMoney(pHVar12,0);
      lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
      if (*(int *)(this + 0x3b8) == 1) {
        uVar3 = *(uint *)(lVar9 + 0x8928) % 10000 + iVar5 * 10000;
        if (uVar3 <= uVar6) {
          *(uint *)(lVar9 + 0x8928) = uVar3;
          CGameSession::SendPlayerTradeUpdate(*(CGameSession **)PTR_s_instance_100f7da70);
          lVar9 = 0x2b0;
          lVar10 = 0x2a0;
LAB_100315fa4:
          *(undefined1 *)(*(long *)(this + lVar10) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + lVar9) + 0x103) = 0;
          goto LAB_100315fb4;
        }
      }
      else if (*(int *)(this + 0x3b8) == 2) {
        uVar3 = iVar5 * 100 + (*(uint *)(lVar9 + 0x8928) / 10000) * 10000;
        if (uVar3 <= uVar6) {
          *(uint *)(lVar9 + 0x8928) = uVar3;
          CGameSession::SendPlayerTradeUpdate(*(CGameSession **)PTR_s_instance_100f7da70);
          lVar9 = 0x2b8;
          lVar10 = 0x2a8;
          goto LAB_100315fa4;
        }
      }
      else {
LAB_100315fb4:
        UpdateItem(this);
      }
    }
  }
  else {
    lVar9 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
    CGameSession::SendPlayerTradeCancel
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar9 + 0x8920));
    lVar10 = ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
    *(undefined8 *)(lVar9 + 0x8920) = 0;
    *(undefined4 *)(lVar9 + 0x8928) = 0;
    *(undefined1 *)(lVar9 + 0x8990) = 0;
    *(undefined8 *)(lVar9 + 0x892c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar9 + 0x8934) = 0xffffffffffffffff;
    *(undefined8 *)(lVar9 + 0x893c) = 0xffffffffffffffff;
    *(undefined8 *)(lVar9 + 0x8950) = 0;
    *(undefined8 *)(lVar9 + 0x8948) = 0;
    *(undefined8 *)(lVar9 + 0x8960) = 0;
    *(undefined8 *)(lVar9 + 0x8958) = 0;
    *(undefined8 *)(lVar9 + 0x8970) = 0;
    *(undefined8 *)(lVar9 + 0x8968) = 0;
    *(undefined8 *)(lVar9 + 0x8980) = 0;
    *(undefined8 *)(lVar9 + 0x8978) = 0;
    *(undefined8 *)(lVar9 + 0x8988) = 0;
    PlayerTradeTargetData::Reset((PlayerTradeTargetData *)(lVar10 + 0x8998));
    (**(code **)(*(long *)this + 0x88))(this,0,1);
    ObjectMgr::GetHero(*(ObjectMgr **)puVar4);
    pcVar11 = (char *)CStringManager::GetString(0x410);
    Hero::ReportError(pcVar11,0);
    uVar13 = (uint)local_48._7_1_;
  }
  if ((uVar13 >> 7 & 1) == 0) {
    return;
  }
LAB_100315fc0:
  operator_delete(local_58);
  return;
}
