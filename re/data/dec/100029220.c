// ==== HandlePlaySound @ 100029220 ====

/* CGameSession::HandlePlaySound(INetPacket&) */

void __thiscall CGameSession::HandlePlaySound(CGameSession *this,INetPacket *param_1)

{
  uint uVar1;
  
  uVar1 = *(uint *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
  *(long *)(param_1 + 0x18) = *(long *)(param_1 + 0x18) + 4;
  CSoundUtility::PlaySoundItem(uVar1,(vector3d *)0x0,0,true,1.0);
  return;
}
