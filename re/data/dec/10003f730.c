// ==== HandlePriceOfRuneConsumptionList @ 10003f730 ====

/* CGameSession::HandlePriceOfRuneConsumptionList(INetPacket&) */

CGameSession * __thiscall
CGameSession::HandlePriceOfRuneConsumptionList(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined4 *puVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  int iVar7;
  undefined4 uVar8;
  int iVar9;
  
  uVar4 = *(long *)(param_1 + 0x18) + 4;
  uVar5 = *(ulong *)(param_1 + 0x28);
  if (uVar4 <= uVar5) {
    lVar6 = *(long *)(param_1 + 0x10);
    iVar7 = *(int *)(lVar6 + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar4;
    if (0 < iVar7) {
      uVar8 = 0;
      iVar9 = 0;
      this = (CGameSession *)&DlgCreatePlayer::s_modify_appearance_price;
      do {
        uVar1 = uVar4 + 4;
        if (uVar5 < uVar1) {
          uVar3 = uVar4;
          uVar4 = uVar1;
          if (uVar1 <= uVar5) goto LAB_10003f808;
LAB_10003f7c8:
          uVar4 = uVar3;
          if (4 < iVar9) goto LAB_10003f81c;
LAB_10003f7d4:
          if (iVar9 == 1) {
            puVar2 = &DlgStore::s_reviveImmediatelyCost;
            goto LAB_10003f7a0;
          }
          puVar2 = &DlgCreatePlayer::s_migration_price;
          if ((iVar9 == 3) || (puVar2 = &DlgStore::s_reviveInstanceImmediatelyCost, iVar9 == 4))
          goto LAB_10003f7a0;
        }
        else {
          iVar9 = *(int *)(lVar6 + uVar4);
          *(ulong *)(param_1 + 0x18) = uVar1;
          uVar4 = uVar4 + 8;
          uVar3 = uVar1;
          if (uVar5 < uVar4) goto LAB_10003f7c8;
LAB_10003f808:
          uVar8 = *(undefined4 *)(lVar6 + uVar3);
          *(ulong *)(param_1 + 0x18) = uVar4;
          if (iVar9 < 5) goto LAB_10003f7d4;
LAB_10003f81c:
          if (iVar9 < 0x32) {
            if (iVar9 == 5) {
              puVar2 = &DlgCreatePlayer::s_modify_name_price;
              goto LAB_10003f7a0;
            }
            if (iVar9 == 7) {
              puVar2 = &DlgCreatePlayer::s_modify_appearance_price;
              goto LAB_10003f7a0;
            }
            goto LAB_10003f7a4;
          }
          if (iVar9 == 0x32) {
            puVar2 = &DlgVIPBuy::s_VIPSilverPrice;
          }
          else {
            if (iVar9 != 0x33) goto LAB_10003f7a4;
            puVar2 = &DlgVIPBuy::s_VIPGoldenPrice;
          }
LAB_10003f7a0:
          *puVar2 = uVar8;
        }
LAB_10003f7a4:
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  return this;
}
