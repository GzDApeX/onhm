// ==== SendFinishQuest @ 100137370 ====

/* WARNING: Removing unreachable block (ram,0x000100137400) */
/* Hero::SendFinishQuest(Object*, int, unsigned int) */

void __thiscall Hero::SendFinishQuest(Hero *this,Object *param_1,int param_2,uint param_3)

{
  undefined **local_180;
  undefined8 local_178;
  undefined8 *local_170;
  undefined8 local_168;
  undefined8 local_160;
  undefined8 uStack_158;
  undefined2 local_150;
  undefined8 local_14c;
  int local_144;
  uint uStack_140;
  long local_48;
  
  local_48 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_168 = 0;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_14c = *(undefined8 *)(param_1 + 8);
  local_180 = &PTR_FUN_100e709f8;
  local_178 = 0x100;
  uStack_158 = 0x10;
  local_160 = 0x10;
  local_150 = 0x447;
  local_170 = &local_14c;
  local_144 = param_2;
  uStack_140 = param_3;
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_180);
  local_180 = &PTR_FUN_100e709f8;
  if ((local_170 != (undefined8 *)0x0) && (local_170 != &local_14c)) {
    operator_delete__(local_170);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_48) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
