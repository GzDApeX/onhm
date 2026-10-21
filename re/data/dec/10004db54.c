// ==== HandleLeaderAllotList @ 10004db54 ====

/* CGameSession::HandleLeaderAllotList(INetPacket&) */

void __thiscall CGameSession::HandleLeaderAllotList(CGameSession *this,INetPacket *param_1)

{
  char *****pppppcVar1;
  void *pvVar2;
  uint uVar3;
  ulong uVar4;
  long lVar5;
  ulong uVar6;
  DlgLootAssign *this_00;
  ulonglong unaff_x21;
  int unaff_w22;
  ulong uVar7;
  uint uVar8;
  uint uVar9;
  char ****local_78;
  undefined8 local_70;
  ulong local_68;
  
  if (*(long *)(this + 0x5c0) != 0) {
    uVar4 = *(ulong *)(param_1 + 0x18);
    uVar7 = uVar4 + 8;
    uVar6 = *(ulong *)(param_1 + 0x28);
    if (uVar7 <= uVar6) {
      unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar7;
      uVar4 = uVar7;
    }
    uVar7 = uVar4 + 4;
    if (uVar7 <= uVar6) {
      unaff_w22 = *(int *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar7;
      uVar4 = uVar7;
    }
    if (uVar6 < uVar4 + 1) {
      uVar8 = 0;
    }
    else {
      uVar8 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + uVar4);
      *(ulong *)(param_1 + 0x18) = uVar4 + 1;
    }
    lVar5 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if (((((lVar5 != 0) && (*(char *)(lVar5 + 0x7fc) == '\x01')) &&
         (this_00 = *(DlgLootAssign **)(lVar5 + 0x2d8), this_00 != (DlgLootAssign *)0x0)) &&
        ((lVar5 = *(long *)(lVar5 + 0x2d0), lVar5 != 0 &&
         (*(ulonglong *)(lVar5 + 0xd8) == unaff_x21)))) &&
       ((*(long *)(lVar5 + 8) != 0 && (*(char *)(*(long *)(lVar5 + 8) + 0x103) == '\x01')))) {
      DlgLootAssign::ClearItem(this_00);
      DlgLootAssign::SetAssignTarget(this_00,unaff_x21,unaff_w22);
      local_78 = (char ****)0x0;
      local_70 = 0;
      local_68 = 0;
      if (uVar8 != 0) {
        uVar9 = 0;
        do {
          uVar4 = *(ulong *)(param_1 + 0x18);
          uVar7 = uVar4 + 8;
          if (uVar7 <= *(ulong *)(param_1 + 0x28)) {
            unaff_x21 = *(ulonglong *)(*(long *)(param_1 + 0x10) + uVar4);
            *(ulong *)(param_1 + 0x18) = uVar7;
            uVar4 = uVar7;
          }
          if (*(ulong *)(param_1 + 0x28) < uVar4 + 2) {
            uVar3 = 0;
            if (-1 < (long)local_68) goto LAB_10004dca0;
LAB_10004dcc4:
            *(char *)local_78 = '\0';
            local_70 = 0;
          }
          else {
            uVar3 = (uint)*(ushort *)(*(long *)(param_1 + 0x10) + uVar4);
            *(ulong *)(param_1 + 0x18) = uVar4 + 2;
            if ((long)local_68 < 0) goto LAB_10004dcc4;
LAB_10004dca0:
            local_78 = (char ****)((ulong)local_78 & 0xffffffffffffff00);
            local_68 = local_68 & 0xffffffffffffff;
          }
          if ((uVar3 != 0) &&
             (uVar7 = (ulong)uVar3,
             uVar7 <= (ulong)(*(long *)(param_1 + 0x28) - *(long *)(param_1 + 0x18)))) {
            if ((long)local_68 < 0) {
              *(char *)local_78 = '\0';
              local_70 = 0;
            }
            else {
              local_78 = (char ****)((ulong)local_78 & 0xffffffffffffff00);
              local_68 = local_68 & 0xffffffffffffff;
            }
            pvVar2 = operator_new__(uVar7);
            uVar4 = *(long *)(param_1 + 0x18) + uVar7;
            if (uVar4 <= *(ulong *)(param_1 + 0x28)) {
              _memcpy(pvVar2,(void *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),uVar7);
              *(ulong *)(param_1 + 0x18) = uVar4;
            }
            std::string::append((char *)&local_78,(ulong)pvVar2);
            operator_delete__(pvVar2);
          }
          pppppcVar1 = (char *****)local_78;
          if (-1 < (long)local_68) {
            pppppcVar1 = &local_78;
          }
          DlgLootAssign::AddItem(this_00,unaff_x21,(char *)pppppcVar1);
          uVar9 = uVar9 + 1;
        } while (uVar9 < uVar8);
      }
      (**(code **)(*(long *)this_00 + 0x88))(this_00,1,1);
      if ((long)local_68 < 0) {
        operator_delete(local_78);
      }
    }
  }
  return;
}
