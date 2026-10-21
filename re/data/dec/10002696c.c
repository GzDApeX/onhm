// ==== HandleQuitGuild @ 10002696c ====

/* CGameSession::HandleQuitGuild(INetPacket&) */

void __thiscall CGameSession::HandleQuitGuild(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  Object *this_00;
  
  this_00 = (Object *)ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (this_00 != (Object *)0x0) {
    uVar1 = *(long *)(param_1 + 0x18) + 4;
    if ((*(ulong *)(param_1 + 0x28) < uVar1) ||
       (iVar2 = *(int *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18)),
       *(ulong *)(param_1 + 0x18) = uVar1, iVar2 != 0)) {
      (**(code **)(**(long **)(*(long *)PTR_s_instance_100f7db78 + 0x410) + 0x88))
                (*(long **)(*(long *)PTR_s_instance_100f7db78 + 0x410),0,1);
      Object::SetU32Value(this_00,0x42,0);
      *(undefined4 *)(this_00 + 0x2b40) = 0;
      *(undefined4 *)(this_00 + 0x7eb0) = 0;
    }
  }
  return;
}
