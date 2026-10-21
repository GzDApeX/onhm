// ==== _DoInteractive @ 100313188 ====

/* DlgTopBar::_DoInteractive(int) */

DlgTopBar * __thiscall DlgTopBar::_DoInteractive(DlgTopBar *this,int param_1)

{
  int iVar1;
  Unit *this_00;
  Object *pOVar2;
  DlgTopBar *pDVar3;
  undefined8 uVar4;
  ulong uVar5;
  char *pcVar6;
  undefined8 uVar7;
  
  if ((uint)param_1 < 0x10) {
    this_00 = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    pOVar2 = (Object *)Unit::GetTarget(this_00);
    this = (DlgTopBar *)pOVar2;
    if (((pOVar2 != (Object *)0x0) && (((**(uint **)(pOVar2 + 0x18) ^ 0xffffffff) & 10) == 0)) &&
       (this = (DlgTopBar *)(**(code **)(*(long *)this_00 + 0x148))(this_00,pOVar2),
       ((ulong)this & 1) == 0)) {
      if (param_1 < 6) {
        if ((uint)param_1 < 6) {
          pDVar3 = (DlgTopBar *)Hero::SendGetQuests((Hero *)this_00,pOVar2,0);
          return pDVar3;
        }
      }
      else {
        if (10 < param_1) {
          if (param_1 == 0xb) {
            iVar1 = DlgChatControl::IsPlayerMaskOff(*(ulonglong *)(pOVar2 + 8));
            if (iVar1 == 0) {
              pDVar3 = (DlgTopBar *)
                       CGameSession::SendPlayerTradeRequest
                                 (*(CGameSession **)PTR_s_instance_100f7da70,
                                  *(ulonglong *)(pOVar2 + 8));
              return pDVar3;
            }
          }
          else {
            if (param_1 != 0xf) {
              return this;
            }
            iVar1 = (**(code **)(*(long *)this_00 + 0x128))(this_00);
            if ((iVar1 == 0) || (iVar1 = (**(code **)(*(long *)pOVar2 + 0x128))(pOVar2), iVar1 == 0)
               ) {
              uVar5 = Object::HasFlag((Object *)this_00,0x43,8);
              if (((uVar5 & 1) != 0) ||
                 (iVar1 = Object::HasFlag((Object *)this_00,0x43,4), iVar1 != 0)) {
                pcVar6 = (char *)GetErrorMessage(0xa012);
                Hero::ReportError(pcVar6,0);
              }
            }
            else {
              uVar7 = *(undefined8 *)PTR_s_instance_100f7db78;
              uVar4 = CStringManager::GetString(0x3df);
              IGM::ReceiveMsg(uVar7,9,0,"",0,"",uVar4,"",0xffffffff);
            }
            iVar1 = DlgChatControl::IsPlayerMaskOff(*(ulonglong *)(pOVar2 + 8));
            if (iVar1 == 0) {
              pDVar3 = (DlgTopBar *)CGameSession::SendRequestDuelWithTarget();
              return pDVar3;
            }
          }
          pcVar6 = (char *)CStringManager::GetString(0x20a5);
          pDVar3 = (DlgTopBar *)Hero::ReportError(pcVar6,0);
          return pDVar3;
        }
        if (param_1 == 6) {
          this = (DlgTopBar *)
                 IGM::SetVenderGuid(*(IGM **)PTR_s_instance_100f7db78,*(ulonglong *)(pOVar2 + 8));
          if ((int)this != 0) {
            pDVar3 = (DlgTopBar *)
                     CGameSession::SendHelloProfiteer
                               (*(CGameSession **)PTR_s_instance_100f7da70,
                                *(ulonglong *)(pOVar2 + 8));
            return pDVar3;
          }
        }
        else if (param_1 == 7) {
          pDVar3 = (DlgTopBar *)
                   CGameSession::SendGossipHello
                             (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(pOVar2 + 8))
          ;
          return pDVar3;
        }
      }
    }
  }
  return this;
}
