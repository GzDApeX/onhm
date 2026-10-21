// ==== HandleAddGuild @ 100026878 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CGameSession::HandleAddGuild(INetPacket&) */

void __thiscall CGameSession::HandleAddGuild(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  uint uVar2;
  int iVar3;
  Object *this_00;
  char *pcVar4;
  undefined8 uVar5;
  long *plVar6;
  
  this_00 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 == (Object *)0x0) {
    return;
  }
  uVar1 = *(long *)(param_1 + 0x18) + 4;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
LAB_1000268b0:
    iVar3 = 0x516;
  }
  else {
    uVar2 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
    if (0 < (int)uVar2) {
      uVar5 = CStringManager::GetString(0x347);
      Hero::ReportError(uVar5,_DAT_100fdade8,0,0);
      Object::SetU32Value(this_00,0x42,uVar2);
      goto LAB_100026908;
    }
    if (uVar2 == 0xfffffffd) goto LAB_1000268b0;
    iVar3 = 0x346;
  }
  pcVar4 = (char *)CStringManager::GetString(iVar3);
  Hero::ReportError(pcVar4,0);
LAB_100026908:
  plVar6 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x508);
  if ((plVar6 != (long *)0x0) && (iVar3 = (**(code **)(*plVar6 + 0xa0))(plVar6), iVar3 != 0)) {
                    /* WARNING: Could not recover jumptable at 0x00010002694c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(*plVar6 + 0x88))(plVar6,0,1);
    return;
  }
  return;
}
