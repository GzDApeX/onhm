// ==== SendWriteMailRequest @ 1001608e0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* MailSystem::SendWriteMailRequest(std::string const&, std::string const&, std::string const&, int,
   unsigned int, int, unsigned int, int, unsigned int, int, unsigned int, int, unsigned int, int,
   int) */

void MailSystem::SendWriteMailRequest
               (string *param_1,string *param_2,string *param_3,int param_4,uint param_5,int param_6
               ,uint param_7,int param_8,uint param_9,int param_10,uint param_11,int param_12,
               uint param_13,int param_14,int param_15)

{
  ulong uVar1;
  bool bVar2;
  string *psVar3;
  ulong uVar4;
  long lVar5;
  int in_stack_00000004;
  int in_stack_0000000c;
  int in_stack_00000014;
  undefined8 local_280;
  undefined4 local_278;
  void *local_270;
  undefined8 uStack_268;
  long lStack_260;
  void *local_258;
  undefined8 local_250;
  long lStack_248;
  void *local_240;
  undefined8 uStack_238;
  long local_230;
  undefined8 local_228;
  undefined4 local_220;
  uint uStack_21c;
  undefined8 local_218;
  undefined8 local_20c;
  undefined8 local_204;
  undefined4 local_1fc;
  undefined8 local_1f8;
  undefined8 uStack_1f0;
  undefined4 local_1e8;
  undefined8 local_1e4;
  undefined8 local_1dc;
  undefined4 local_1d4;
  undefined1 auStack_1d0 [20];
  undefined8 local_1bc;
  undefined8 uStack_1b4;
  undefined4 local_1ac;
  undefined **local_1a8;
  undefined8 local_1a0;
  undefined4 *local_198;
  undefined8 local_190;
  long local_188;
  ulong uStack_180;
  undefined2 local_178;
  undefined4 local_174;
  undefined2 local_170;
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  local_190 = 0;
  local_178 = 0x50e;
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + 1;
  local_1a8 = &PTR_FUN_100e709f8;
  local_1a0 = 0x100;
  local_174 = 2;
  uVar4 = *(ulong *)(param_2 + 8);
  if (-1 < (char)param_2[0x17]) {
    uVar4 = (ulong)(byte)param_2[0x17];
  }
  uStack_180 = _UNK_100d09598;
  local_170 = (undefined2)uVar4;
  local_188 = _DAT_100d09590 + 2;
  uVar4 = uVar4 & 0xffff;
  local_198 = &local_174;
  if (uVar4 != 0) {
    psVar3 = *(string **)param_2;
    if (-1 < (char)param_2[0x17]) {
      psVar3 = param_2;
    }
    uVar1 = local_188 + uVar4;
    if (0x100 < uVar1) {
      (*(code *)PTR_FUN_100e70a10)(&local_1a8,uVar1);
    }
    if (uStack_180 < uVar1) {
      uStack_180 = uVar1;
    }
    _memcpy((void *)((long)local_198 + local_188),psVar3,uVar4);
    local_188 = local_188 + uVar4;
  }
  local_204 = 0;
  local_20c = 0;
  local_1fc = 0;
  uStack_268 = 0;
  local_270 = (void *)0x0;
  local_258 = (void *)0x0;
  lStack_260 = 0;
  lStack_248 = 0;
  local_250 = 0;
  uStack_238 = 0;
  local_240 = (void *)0x0;
  local_230 = 0;
  local_1f8 = 0xffffffffffffffff;
  uStack_1f0 = 0xffffffffffffffff;
  local_1dc = 0;
  local_1e4 = 0;
  local_1e8 = 0xffffffff;
  local_1d4 = 0;
  _memset_pattern16(auStack_1d0,&DAT_100d11120,0x14);
  local_1ac = 0;
  uStack_1b4 = 0;
  local_1bc = 0;
  local_280 = 0;
  local_278 = (undefined4)*(undefined8 *)(*(long *)PTR_s_instance_100f7dbe0 + 0x88);
  std::string::operator=((string *)&local_270,param_2);
  std::string::operator=((string *)&local_258,param_3);
  std::string::operator=((string *)&local_240,(string *)(ulong)(uint)param_4);
  local_228 = DAT_100d11130;
  local_220 = 0;
  local_218 = 0;
  bVar2 = param_6 != 0;
  if (bVar2) {
    local_20c = CONCAT44(local_20c._4_4_,param_6);
    local_228._4_4_ = (undefined4)((ulong)DAT_100d11130 >> 0x20);
    local_228 = CONCAT44(local_228._4_4_,1);
    local_1f8 = CONCAT44(local_1f8._4_4_,param_7);
  }
  uVar4 = (ulong)bVar2;
  if (param_8 != 0) {
    *(int *)((long)&local_20c + uVar4 * 4) = param_8;
    *(uint *)((long)&local_1f8 + uVar4 * 4) = param_9;
    uVar4 = (ulong)(bVar2 + 1);
    local_228 = CONCAT44(local_228._4_4_,bVar2 + 1);
  }
  if (in_stack_00000004 != 0) {
    *(int *)((long)&local_20c + uVar4 * 4) = in_stack_00000004;
    local_228 = CONCAT44(local_228._4_4_,(int)uVar4 + 1);
    *(int *)((long)&local_1f8 + uVar4 * 4) = param_10;
  }
  if (in_stack_0000000c != 0) {
    *(int *)((long)&local_20c + (long)(int)local_228 * 4) = in_stack_0000000c;
    lVar5 = (long)(int)local_228;
    local_228 = CONCAT44(local_228._4_4_,(int)local_228 + 1);
    *(uint *)((long)&local_1f8 + lVar5 * 4) = param_11;
  }
  if (in_stack_00000014 != 0) {
    *(int *)((long)&local_20c + (long)(int)local_228 * 4) = in_stack_00000014;
    lVar5 = (long)(int)local_228;
    local_228 = CONCAT44(local_228._4_4_,(int)local_228 + 1);
    *(int *)((long)&local_1f8 + lVar5 * 4) = param_12;
  }
  uStack_21c = param_5;
  FUN_100160c74(&local_280,&local_1a8);
  CClientSession::SendPacket(*(CClientSession **)PTR_s_instance_100f7da70,(INetPacket *)&local_1a8);
  if (local_230 < 0) {
    operator_delete(local_240);
  }
  if (lStack_248 < 0) {
    operator_delete(local_258);
  }
  if (lStack_260 < 0) {
    operator_delete(local_270);
  }
  local_1a8 = &PTR_FUN_100e709f8;
  if ((local_198 != (undefined4 *)0x0) && (local_198 != &local_174)) {
    operator_delete__(local_198);
  }
  INetPacket::s_total_cnt = INetPacket::s_total_cnt + -1;
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
