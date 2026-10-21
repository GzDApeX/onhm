// ==== SendLocalModelPhyMD5 @ 1000422e0 ====

/* CGameSession::SendLocalModelPhyMD5(std::string const&) */

void __thiscall CGameSession::SendLocalModelPhyMD5(CGameSession *this,string *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 *puVar3;
  ulong uVar4;
  undefined2 uVar5;
  int iVar6;
  undefined **local_1a0;
  ulong local_198;
  undefined2 *local_190;
  undefined8 local_188;
  long local_180;
  ulong uStack_178;
  undefined2 local_170;
  undefined2 local_16c [130];
  long local_68;
  
  local_68 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (((DAT_100fdb218 & 1) == 0) && (iVar6 = ___cxa_guard_acquire(&DAT_100fdb218), iVar6 != 0)) {
    FUN_10001e3dc(&DAT_100fdb200,"aefff31e50cc293ac21663f89a2b1043");
    ___cxa_atexit(PTR__string_100f7c220,&DAT_100fdb200,0x100000000);
    ___cxa_guard_release(&DAT_100fdb218);
  }
  if ((*(long *)PTR_s_instance_100f7db78 != 0) && (((byte)this[0x651] & 1) == 0)) {
    uVar2 = *(ulong *)(param_1 + 8);
    if (-1 < (char)param_1[0x17]) {
      uVar2 = (ulong)(byte)param_1[0x17];
    }
    if (uVar2 != 0) {
      this[0x651] = (CGameSession)0x1;
      local_188 = 0;
      local_170 = 0xa59;
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
      uVar2 = DAT_100fdb208;
      if (-1 < (char)DAT_100fdb217) {
        uVar2 = (ulong)DAT_100fdb217;
      }
      local_1a0 = &PTR_FUN_100e709f8;
      local_198 = 0x100;
      uVar5 = (undefined2)uVar2;
      uStack_178 = 2;
      local_180 = 2;
      uVar2 = uVar2 & 0xffff;
      local_190 = local_16c;
      local_16c[0] = uVar5;
      if (uVar2 != 0) {
        puVar3 = DAT_100fdb200;
        if (-1 < (char)DAT_100fdb217) {
          puVar3 = &DAT_100fdb200;
        }
        uVar1 = uVar2 + 2;
        if (0xfe < uVar2) {
          uVar4 = uVar1;
          if (uVar1 < 0x201) {
            uVar4 = 0x200;
          }
          local_190 = operator_new__(uVar4);
          *local_190 = uVar5;
          local_198 = uVar4;
        }
        uStack_178 = uVar1;
        _memcpy(local_190 + 1,puVar3,uVar2);
        local_180 = local_180 + uVar2;
      }
      CClientSession::SendPacket
                (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a0);
      local_1a0 = &PTR_FUN_100e709f8;
      if ((local_190 != (undefined2 *)0x0) && (local_190 != local_16c)) {
        operator_delete__(local_190);
      }
      INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_68) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
