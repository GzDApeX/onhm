// ==== LoadAchievement @ 10002c754 ====

/* CGameSession::LoadAchievement(INetPacket&) */

void __thiscall CGameSession::LoadAchievement(CGameSession *this,INetPacket *param_1)

{
  long *plVar1;
  ulonglong uVar2;
  
  uVar2 = *(ulonglong *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 8;
  plVar1 = (long *)ObjectMgr::GetUnit(*(ObjectMgr **)PTR_s_instance_100f7dbe0,uVar2);
  if ((plVar1 != (long *)0x0) && (((*(uint *)plVar1[3] ^ 0xffffffff) & 0x20a) == 0)) {
                    /* WARNING: Could not recover jumptable at 0x00010002c7b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar1 + 0x378))(plVar1,param_1);
    return;
  }
  return;
}
