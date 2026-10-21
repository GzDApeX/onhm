// ==== SendCheckVIPQuests @ 1000447a8 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::SendCheckVIPQuests(unsigned long long, bool) */

void __thiscall CGameSession::SendCheckVIPQuests(CGameSession *this,ulonglong param_1,bool param_2)

{
  long lVar1;
  long lVar2;
  undefined **local_180;
  undefined8 local_178;
  ulonglong *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  ulonglong local_14c;
  undefined1 local_144;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  lVar2 = System::CurrentTimeMillis();
  lVar1 = DAT_100fdb240;
  if (((!param_2) || (lVar1 = lVar2, DAT_100fdb240 == 0)) || (3000 < (ulong)(lVar2 - DAT_100fdb240))
     ) {
    DAT_100fdb240 = lVar1;
    local_168 = 0;
    local_150 = 0xacc;
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
    local_180 = &PTR_FUN_100e709f8;
    local_178 = 0x100;
    uStack_158 = _UNK_100d094d8;
    local_160 = 9;
    local_170 = &local_14c;
    local_14c = param_1;
    local_144 = param_2;
    CClientSession::SendPacket
              (*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
    local_180 = &PTR_FUN_100e709f8;
    if ((local_170 != (ulonglong *)0x0) && (local_170 != &local_14c)) {
      operator_delete__(local_170);
    }
    INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_48) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
