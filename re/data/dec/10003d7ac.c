// ==== HandleSubscriptionTime @ 10003d7ac ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleSubscriptionTime(INetPacket&) */

void __thiscall CGameSession::HandleSubscriptionTime(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  int unaff_w20;
  int unaff_w22;
  int unaff_w23;
  int unaff_w24;
  int unaff_w25;
  int unaff_w26;
  int unaff_w28;
  int in_stack_ffffffffffffff88;
  int in_stack_ffffffffffffff90;
  int local_6c;
  int local_68;
  int local_64;
  
  uVar5 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar5 + 4;
  uVar4 = *(ulong *)(param_1 + 0x28);
  if (uVar1 <= uVar4) {
    local_64 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar5 + 8;
    uVar5 = uVar1;
    uVar1 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar4) {
    local_68 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar5 = uVar1;
  }
  if (uVar2 <= uVar4) {
    local_6c = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar5 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar4) {
    unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar5 = uVar2;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar4) {
    unaff_w23 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar5 = uVar1;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar4) {
    unaff_w24 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar5 = uVar2;
  }
  if (uVar1 <= uVar4) {
    unaff_w25 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
    uVar1 = uVar1 + 4;
  }
  uVar2 = uVar1;
  if (uVar1 <= uVar4) {
    unaff_w26 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar2 = uVar1 + 4;
    uVar5 = uVar1;
  }
  if (uVar2 <= uVar4) {
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar5 = uVar2;
    uVar2 = uVar2 + 4;
  }
  uVar1 = uVar2;
  if (uVar2 <= uVar4) {
    unaff_w28 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar2;
    uVar1 = uVar2 + 4;
    uVar5 = uVar2;
  }
  if (uVar1 <= uVar4) {
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar5 = uVar1;
    uVar1 = uVar1 + 4;
  }
  if (uVar1 <= uVar4) {
    unaff_w20 = *(int *)(*(long *)(param_1 + 0x10) + uVar5);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar1 = uVar1 + 4;
  }
  if (uVar1 <= uVar4) {
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  lVar3 = Game::GetStore(*(Game **)PTR_s_instance_100f7db88);
  if (lVar3 != 0) {
    CStoreFacade::setExpiredTime
              ((int)lVar3,unaff_w25,local_64,local_68,local_6c,unaff_w22,unaff_w23,unaff_w24,
               unaff_w26,unaff_w28,unaff_w20,in_stack_ffffffffffffff88,in_stack_ffffffffffffff90);
  }
  return;
}
