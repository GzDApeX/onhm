// ==== HandleGetGuildInfo @ 1000275a8 ====

/* CGameSession::HandleGetGuildInfo(INetPacket&) */

void __thiscall CGameSession::HandleGetGuildInfo(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  undefined *puVar2;
  int iVar3;
  CGameSession *this_00;
  DlgGuildList *this_01;
  long *plVar4;
  GMember_Info_Client *pGVar5;
  long lVar6;
  long lVar7;
  
  lVar6 = *(long *)(this + 0x5c0);
  if (lVar6 != 0) {
    uVar1 = *(long *)(param_1 + 0x18) + 4;
    if ((*(ulong *)(param_1 + 0x28) < uVar1) ||
       (iVar3 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
       *(ulong *)(param_1 + 0x18) = uVar1, iVar3 == 0)) {
      iVar3 = 0;
      *(undefined4 *)(lVar6 + 0x2b40) = 0;
      *(undefined4 *)(lVar6 + 0x7eb0) = 0;
    }
    else {
      this_00 = (CGameSession *)UnpackGuildInfo(this,(GuildInformation *)(lVar6 + 0x2b40),param_1);
      iVar3 = *(int *)(lVar6 + 0x2c10);
      *(int *)(lVar6 + 0x7eb0) = iVar3;
      if (*(short *)(param_1 + 0x30) == 0x869) {
        if (*(long *)(param_1 + 0x18) + 4U <= *(ulong *)(param_1 + 0x28)) {
          iVar3 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
          *(int *)(lVar6 + 0x7eb0) = iVar3;
          *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
        }
        if (0 < iVar3) {
          lVar7 = 0;
          pGVar5 = (GMember_Info_Client *)(lVar6 + 0x2c30);
          do {
            this_00 = (CGameSession *)UnpackGuildMemberInfo(this_00,pGVar5,param_1);
            lVar7 = lVar7 + 1;
            iVar3 = *(int *)(lVar6 + 0x7eb0);
            pGVar5 = pGVar5 + 0x58;
          } while (lVar7 < iVar3);
        }
      }
    }
    if ((*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) != 0) &&
       (this_01 = *(DlgGuildList **)(*(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178) + 0x4f0),
       this_01 != (DlgGuildList *)0x0)) {
      DlgGuildList::SetGuildMemberList(this_01,iVar3);
    }
  }
  puVar2 = PTR_s_instance_100f7db78;
  if ((((*(long *)PTR_s_instance_100f7db78 != 0) &&
       (plVar4 = *(long **)(*(long *)PTR_s_instance_100f7db78 + 0x3a0), plVar4 != (long *)0x0)) &&
      (iVar3 = (**(code **)(*plVar4 + 0xa0))(), iVar3 != 0)) &&
     (*(DlgPlayerLink **)(*(long *)puVar2 + 0x3a0) != (DlgPlayerLink *)0x0)) {
    DlgPlayerLink::UpdateGuildInfo(*(DlgPlayerLink **)(*(long *)puVar2 + 0x3a0));
    return;
  }
  return;
}
