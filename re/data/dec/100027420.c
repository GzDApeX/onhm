// ==== HandleGuildChangeRemark @ 100027420 ====

/* CGameSession::HandleGuildChangeRemark(INetPacket&) */

void __thiscall CGameSession::HandleGuildChangeRemark(CGameSession *this,INetPacket *param_1)

{
  undefined *puVar1;
  int iVar2;
  long lVar3;
  void *pvVar4;
  string *this_00;
  long lVar5;
  ulong uVar6;
  long lVar7;
  ulong uVar8;
  ulong uVar9;
  void *local_68;
  undefined8 uStack_60;
  long local_58;
  
  lVar3 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (lVar3 != 0) {
    local_68 = (void *)0x0;
    uStack_60 = 0;
    local_58 = 0;
    uVar6 = *(long *)(param_1 + 0x18) + 2;
    uVar9 = *(ulong *)(param_1 + 0x28);
    if (uVar6 <= uVar9) {
      uVar8 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
      *(ulong *)(param_1 + 0x18) = uVar6;
      local_68 = (void *)0x0;
      local_58 = 0;
      if ((uVar8 != 0) && (uVar8 <= uVar9 - uVar6)) {
        pvVar4 = operator_new__(uVar8);
        if (uVar6 + uVar8 <= uVar9) {
          _memcpy(pvVar4,(void *)(*(long *)(param_1 + 0x10) + uVar6),uVar8);
          *(ulong *)(param_1 + 0x18) = uVar6 + uVar8;
        }
        std::string::append((char *)&local_68,(ulong)pvVar4);
        operator_delete__(pvVar4);
      }
    }
    puVar1 = PTR_s_instance_100f7db78;
    lVar5 = *(long *)PTR_s_instance_100f7db78;
    lVar7 = *(long *)(lVar5 + 0x500);
    if (lVar7 != 0) {
      uVar6 = (ulong)*(uint *)(lVar3 + 0x7eb0);
      if (0 < (int)*(uint *)(lVar3 + 0x7eb0)) {
        this_00 = (string *)(lVar3 + 0x2c48);
        do {
          if (*(int *)(this_00 + 0x28) == *(int *)(lVar7 + 0x364)) {
            std::string::operator=(this_00,(string *)&local_68);
            lVar5 = *(long *)puVar1;
            break;
          }
          this_00 = this_00 + 0x58;
          uVar6 = uVar6 - 1;
        } while (uVar6 != 0);
      }
      *(undefined4 *)(lVar7 + 0x364) = 0;
    }
    iVar2 = (**(code **)(**(long **)(lVar5 + 0x4f0) + 0xa0))();
    if (iVar2 != 0) {
      SendGetGuildMemberInfo(this);
    }
    if (local_58 < 0) {
      operator_delete(local_68);
    }
  }
  return;
}
