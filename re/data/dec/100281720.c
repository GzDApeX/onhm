// ==== HyperlinkCallback @ 100281720 ====

/* DlgNPCChat::HyperlinkCallback(void*) */

void __thiscall DlgNPCChat::HyperlinkCallback(DlgNPCChat *this,void *param_1)

{
  uint uVar1;
  undefined *puVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  
  puVar2 = PTR_s_instance_100f7dbe0;
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if ((lVar3 == 0) || (*(ulonglong *)(this + 0x290) == 0)) {
    lVar3 = 0;
  }
  else {
    lVar3 = ObjectMgr::GetUnit(*(ObjectMgr **)puVar2,*(ulonglong *)(this + 0x290));
  }
  puVar2 = PTR_s_instance_100f7da70;
  uVar4 = *(long *)((long)param_1 + 0x68) - *(long *)((long)param_1 + 0x60);
  if (0 < (int)(uVar4 >> 2)) {
    uVar5 = 0;
    do {
      if (lVar3 == 0) {
        if (*(ulonglong *)(this + 0x2a0) != 0) {
          CGameSession::SendGossipChoose
                    (*(CGameSession **)puVar2,*(ulonglong *)(this + 0x2a0),
                     *(uint *)(*(long *)((long)param_1 + 0x60) + uVar5 * 4),2,0);
          *(undefined8 *)(this + 0x2a0) = 0;
        }
      }
      else {
        CGameSession::SendGossipChoose
                  (*(CGameSession **)puVar2,*(ulonglong *)(lVar3 + 8),
                   *(uint *)(*(long *)((long)param_1 + 0x60) + uVar5 * 4),2,0);
      }
      uVar5 = uVar5 + 1;
    } while ((uVar4 >> 2 & 0x7fffffff) != uVar5);
  }
  if (*(int *)((long)param_1 + 0x50) == 7) {
    uVar1 = *(uint *)((long)param_1 + 0x54);
    if ((int)uVar1 < 1) {
      if (uVar1 != 0) {
                    /* WARNING: Could not recover jumptable at 0x000100281858. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)(*(long *)this + 0x88))(this,0,1);
        return;
      }
      if (lVar3 != 0) {
        CGameSession::SendGossipBack
                  (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar3 + 8));
        return;
      }
    }
    else if (lVar3 != 0) {
      CGameSession::SendGossipChoose
                (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(lVar3 + 8),uVar1,1,
                 *(uint *)(this + 0x298));
      return;
    }
  }
  return;
}
