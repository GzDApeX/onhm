// ==== SendRequestDuelWithTarget @ 10002c450 ====

/* CGameSession::SendRequestDuelWithTarget() */

void CGameSession::SendRequestDuelWithTarget(void)

{
  int iVar1;
  Unit *this;
  long lVar2;
  char *pcVar3;
  char local_200 [128];
  undefined **local_180;
  undefined8 local_178;
  undefined8 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  undefined8 local_14c [32];
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  this = (Unit *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  lVar2 = Unit::GetTarget(this);
  if ((*(long *)(this + 0x508) != 0) && (**(int **)(lVar2 + 0x18) == 0x20a)) {
    iVar1 = (**(code **)(*(long *)(lVar2 + 0x20) + 0xc0))();
    if (iVar1 != 0) {
      pcVar3 = (char *)CStringManager::GetString(0x508);
      if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
        Hero::ReportError(pcVar3,0);
        return;
      }
      goto LAB_10002c658;
    }
    local_168 = 0;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_150 = 0x196;
    local_14c[0] = *(undefined8 *)(this + 0x508);
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = 8;
    local_160 = 8;
    local_170 = local_14c;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
    if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
       (*(char *)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x7fc) == '\x01')) {
      local_200[0x68] = '\0';
      local_200[0x69] = '\0';
      local_200[0x6a] = '\0';
      local_200[0x6b] = '\0';
      local_200[0x6c] = '\0';
      local_200[0x6d] = '\0';
      local_200[0x6e] = '\0';
      local_200[0x6f] = '\0';
      local_200[0x60] = '\0';
      local_200[0x61] = '\0';
      local_200[0x62] = '\0';
      local_200[99] = '\0';
      local_200[100] = '\0';
      local_200[0x65] = '\0';
      local_200[0x66] = '\0';
      local_200[0x67] = '\0';
      local_200[0x78] = '\0';
      local_200[0x79] = '\0';
      local_200[0x7a] = '\0';
      local_200[0x7b] = '\0';
      local_200[0x7c] = '\0';
      local_200[0x7d] = '\0';
      local_200[0x7e] = '\0';
      local_200[0x7f] = '\0';
      local_200[0x70] = '\0';
      local_200[0x71] = '\0';
      local_200[0x72] = '\0';
      local_200[0x73] = '\0';
      local_200[0x74] = '\0';
      local_200[0x75] = '\0';
      local_200[0x76] = '\0';
      local_200[0x77] = '\0';
      local_200[0x48] = '\0';
      local_200[0x49] = '\0';
      local_200[0x4a] = '\0';
      local_200[0x4b] = '\0';
      local_200[0x4c] = '\0';
      local_200[0x4d] = '\0';
      local_200[0x4e] = '\0';
      local_200[0x4f] = '\0';
      local_200[0x40] = '\0';
      local_200[0x41] = '\0';
      local_200[0x42] = '\0';
      local_200[0x43] = '\0';
      local_200[0x44] = '\0';
      local_200[0x45] = '\0';
      local_200[0x46] = '\0';
      local_200[0x47] = '\0';
      local_200[0x58] = '\0';
      local_200[0x59] = '\0';
      local_200[0x5a] = '\0';
      local_200[0x5b] = '\0';
      local_200[0x5c] = '\0';
      local_200[0x5d] = '\0';
      local_200[0x5e] = '\0';
      local_200[0x5f] = '\0';
      local_200[0x50] = '\0';
      local_200[0x51] = '\0';
      local_200[0x52] = '\0';
      local_200[0x53] = '\0';
      local_200[0x54] = '\0';
      local_200[0x55] = '\0';
      local_200[0x56] = '\0';
      local_200[0x57] = '\0';
      local_200[0x28] = '\0';
      local_200[0x29] = '\0';
      local_200[0x2a] = '\0';
      local_200[0x2b] = '\0';
      local_200[0x2c] = '\0';
      local_200[0x2d] = '\0';
      local_200[0x2e] = '\0';
      local_200[0x2f] = '\0';
      local_200[0x20] = '\0';
      local_200[0x21] = '\0';
      local_200[0x22] = '\0';
      local_200[0x23] = '\0';
      local_200[0x24] = '\0';
      local_200[0x25] = '\0';
      local_200[0x26] = '\0';
      local_200[0x27] = '\0';
      local_200[0x38] = '\0';
      local_200[0x39] = '\0';
      local_200[0x3a] = '\0';
      local_200[0x3b] = '\0';
      local_200[0x3c] = '\0';
      local_200[0x3d] = '\0';
      local_200[0x3e] = '\0';
      local_200[0x3f] = '\0';
      local_200[0x30] = '\0';
      local_200[0x31] = '\0';
      local_200[0x32] = '\0';
      local_200[0x33] = '\0';
      local_200[0x34] = '\0';
      local_200[0x35] = '\0';
      local_200[0x36] = '\0';
      local_200[0x37] = '\0';
      local_200[8] = '\0';
      local_200[9] = '\0';
      local_200[10] = '\0';
      local_200[0xb] = '\0';
      local_200[0xc] = '\0';
      local_200[0xd] = '\0';
      local_200[0xe] = '\0';
      local_200[0xf] = '\0';
      local_200[0] = '\0';
      local_200[1] = '\0';
      local_200[2] = '\0';
      local_200[3] = '\0';
      local_200[4] = '\0';
      local_200[5] = '\0';
      local_200[6] = '\0';
      local_200[7] = '\0';
      local_200[0x18] = '\0';
      local_200[0x19] = '\0';
      local_200[0x1a] = '\0';
      local_200[0x1b] = '\0';
      local_200[0x1c] = '\0';
      local_200[0x1d] = '\0';
      local_200[0x1e] = '\0';
      local_200[0x1f] = '\0';
      local_200[0x10] = '\0';
      local_200[0x11] = '\0';
      local_200[0x12] = '\0';
      local_200[0x13] = '\0';
      local_200[0x14] = '\0';
      local_200[0x15] = '\0';
      local_200[0x16] = '\0';
      local_200[0x17] = '\0';
      pcVar3 = (char *)CStringManager::GetString(0x3e0);
      _snprintf(local_200,0x80,pcVar3);
      IGM::ReceiveMsg(*(undefined8 *)PTR_s_instance_100f7db78,9,0,"",0,"",local_200,"",0xffffffff);
    }
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (undefined8 *)0x0) && (local_170 != local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
LAB_10002c658:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
