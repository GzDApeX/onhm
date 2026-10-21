// ==== HandlePlayerRevive @ 10002050c ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandlePlayerRevive(INetPacket&) */

void __thiscall CGameSession::HandlePlayerRevive(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  undefined *puVar3;
  int iVar4;
  Object *this_00;
  long lVar5;
  long *plVar6;
  ulong uVar7;
  ulong uVar8;
  ulonglong unaff_x19;
  uint unaff_w20;
  uint unaff_w21;
  uint unaff_w22;
  uint unaff_w23;
  undefined4 unaff_s8;
  undefined4 unaff_s9;
  undefined4 unaff_s10;
  undefined4 local_7c;
  undefined4 uStack_78;
  undefined4 local_74;
  undefined8 local_70;
  undefined4 local_68;
  
  local_70 = 0;
  local_68 = 0;
  uVar8 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar8 + 8;
  uVar7 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar7) {
    unaff_x19 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar1;
  }
  uVar1 = uVar8 + 4;
  if (uVar1 <= uVar7) {
    unaff_s8 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar8 + 8;
    uVar8 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar7) {
    unaff_s9 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar8 = uVar1;
  }
  if (uVar2 <= uVar7) {
    unaff_s10 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar8 = uVar2;
    uVar2 = uVar2 + 4;
  }
  if (uVar2 <= uVar7) {
    local_70 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar8 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar7) {
    local_70 = CONCAT44(*(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8),(undefined4)local_70);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar8 = uVar2;
  }
  if (uVar1 <= uVar7) {
    local_68 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar7) {
    unaff_w20 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar8 = uVar1;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar7) {
    unaff_w21 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar8 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar7) {
    unaff_w22 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar8 = uVar1;
  }
  if (uVar2 <= uVar7) {
    unaff_w23 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
    *(ulong *)(param_1 + 0x18) = uVar2;
  }
  this_00 = (Object *)ObjectServer::GetUnit(*(ObjectServer **)PTR_s_instance_100f7daa0,unaff_x19);
  if (this_00 != (Object *)0x0) {
    Object::SetU32Value(this_00,7,unaff_w20);
    Object::SetU32Value(this_00,8,unaff_w21);
    Object::SetU32Value(this_00,10,unaff_w22);
    Object::SetU32Value(this_00,0xb,unaff_w23);
    (**(code **)(*(long *)this_00 + 0x48))(this_00,&local_70,0);
    local_7c = unaff_s8;
    uStack_78 = unaff_s9;
    local_74 = unaff_s10;
    (**(code **)(*(long *)this_00 + 0x68))(this_00,&local_7c);
    (**(code **)(*(long *)this_00 + 0x298))(this_00);
    puVar3 = PTR_s_instance_100f7dbe0;
    lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
    if ((((lVar5 != 0) &&
         (lVar5 = ObjectMgr::GetHero(*(ObjectMgr **)puVar3), puVar3 = PTR_s_instance_100f7db78,
         unaff_x19 == *(ulonglong *)(lVar5 + 8))) && (*(long *)PTR_s_instance_100f7db78 != 0)) &&
       ((plVar6 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 1000), plVar6 != (long *)0x0 &&
        (iVar4 = (**(code **)(*plVar6 + 0xa0))(), iVar4 != 0)))) {
      (**(code **)(**(long **)(*(long *)puVar3 + 1000) + 0x88))
                (*(long **)(*(long *)puVar3 + 1000),0,1);
    }
  }
  return;
}
