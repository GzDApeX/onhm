// ==== HandleCharacterListResp @ 10001e504 ====

/* CGameSession::HandleCharacterListResp(INetPacket&) */

void __thiscall CGameSession::HandleCharacterListResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  undefined *puVar3;
  DlgTunnelSelect *this_00;
  Player **ppPVar4;
  Player *this_01;
  LGM *this_02;
  long lVar5;
  ulong uVar6;
  uint unaff_w22;
  ulonglong uVar7;
  long *plVar8;
  int unaff_w24;
  Player **ppPVar9;
  undefined8 unaff_x26;
  
  RequestAccountShop(this,2,1,0);
  puVar3 = PTR_s_instance_100f7db80;
  if (((*(long *)PTR_s_instance_100f7db80 != 0) &&
      (this_00 = *(DlgTunnelSelect **)(*(long *)PTR_s_instance_100f7db80 + 0x328),
      this_00 != (DlgTunnelSelect *)0x0)) && (*(int *)(this_00 + 0x308) == 0)) {
    DlgTunnelSelect::StopWaitForSelectTunnel(this_00);
  }
  uVar6 = *(long *)(param_1 + 0x18) + 4;
  if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
    unaff_w22 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar6;
  }
  *(undefined8 *)(this + 0x5d8) = *(undefined8 *)(this + 0x5d0);
  uVar6 = (ulong)unaff_w22;
  ppPVar4 = operator_new__((ulong)unaff_w22 << 3);
  ppPVar9 = ppPVar4;
  if (unaff_w22 != 0) {
    do {
      uVar1 = *(long *)(param_1 + 0x18) + 8;
      if (uVar1 <= *(ulong *)(param_1 + 0x28)) {
        unaff_x26 = *(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      this_01 = operator_new(0x6f8);
      Player::Player(this_01,0x20a);
      *ppPVar9 = this_01;
      *(undefined8 *)(this_01 + 8) = unaff_x26;
      Player::LoadFromCharacterListPacket((INetPacket *)this_01);
      (**(code **)(*(long *)this_01 + 0xc0))(this_01);
      uVar6 = uVar6 - 1;
      unaff_w24 = 0;
      ppPVar9 = ppPVar9 + 1;
    } while (uVar6 != 0);
  }
  if ((_g_bIsShowBtnTunnelSelect & 1) != 0) {
    uVar6 = *(long *)(param_1 + 0x18) + 4;
    if ((*(ulong *)(param_1 + 0x28) < uVar6) ||
       (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
       *(ulong *)(param_1 + 0x18) = uVar6, iVar2 != 0)) {
      uVar7 = *(ulonglong *)(*(long *)puVar3 + 0x278);
      plVar8 = *(long **)(*(long *)puVar3 + 600);
      UIWaitMgr::CancelWait(*(UIWaitMgr **)PTR_s_instance_100f7dbe8,0x186a3);
      uVar6 = *(long *)(param_1 + 0x18) + 8;
      if (uVar6 <= *(ulong *)(param_1 + 0x28)) {
        unaff_w24 = (int)*(undefined8 *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
        *(ulong *)(param_1 + 0x18) = uVar6;
      }
      if ((uVar7 != 0) &&
         ((plVar8 == (long *)0x0 ||
          (uVar6 = (**(code **)(*plVar8 + 0xa0))(plVar8), (uVar6 & 1) == 0)))) {
        *(undefined1 *)(uVar7 + 0x256) = 1;
        DlgCreatePlayer::ChangeServerChangeName(uVar7,unaff_w24);
      }
    }
  }
  puVar3 = PTR_s_instance_100f7db88;
  (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db88 + 0x180) + 0x38))
            (*(long **)(*(long *)PTR_s_instance_100f7db88 + 0x180),7,1);
  this_02 = *(LGM **)(*(long *)puVar3 + 0x180);
  lVar5 = *(long *)(this_02 + 0x278);
  if (lVar5 != 0) {
    *(undefined1 *)(lVar5 + 0x509) = 0;
  }
  LGM::SetCharacterList(this_02,ppPVar4,unaff_w22);
  __canPlay = 1;
  operator_delete__(ppPVar4);
  return;
}
