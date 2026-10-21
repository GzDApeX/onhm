// ==== RequestTalentPreset @ 10006b0b0 ====

/* CGameSession::RequestTalentPreset(unsigned int, unsigned int, std::string const&) */

bool __thiscall
CGameSession::RequestTalentPreset(CGameSession *this,uint param_1,uint param_2,string *param_3)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  long lVar4;
  INetPacket *pIVar5;
  void *pvVar6;
  undefined8 uVar7;
  undefined8 local_b0;
  undefined8 uStack_a8;
  undefined8 local_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  int local_58;
  undefined4 uStack_54;
  void *local_50;
  
  lVar4 = ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  if (((((lVar4 == 0) || (lVar4 != *(long *)(this + 0x5c0))) ||
       (iVar2 = CClientSession::IsConnectionOk((CClientSession *)this), iVar2 == 0)) ||
      ((((byte)this[0x428] & 1) != 0 || (this[0x42a] != (CGameSession)0x1)))) ||
     (*(int *)(this + 0x40c) == -1)) {
LAB_10006b164:
    bVar1 = false;
  }
  else {
    if (param_1 == 0) {
      uVar7 = 0;
    }
    else {
      if (((this[0x42b] != (CGameSession)0x1) || (*(int *)(this + 0x408) != *(int *)(lVar4 + 8))) ||
         (((param_1 & 0xfffffffe) == 2 && (((byte)this[0x42c] & 1) == 0)))) goto LAB_10006b164;
      uVar7 = *(undefined8 *)(this + 0x400);
    }
    iVar2 = *(int *)(this + 0x40c) + 1;
    FUN_10006b270(&local_58,param_1,iVar2,uVar7,param_2,param_3);
    pvVar6 = (void *)CONCAT44(uStack_54,local_58);
    bVar1 = pvVar6 != local_50;
    if (bVar1) {
      *(int *)(this + 0x40c) = iVar2;
      *(int *)(this + 0x410) = iVar2;
      *(uint *)(this + 0x420) = param_1;
      *(uint *)(this + 0x424) = param_2;
      *(undefined2 *)(this + 0x428) = 1;
      uStack_78 = 0;
      local_80 = 0;
      uStack_68 = 0;
      uStack_70 = 0;
      uStack_98 = 0;
      local_a0 = 0;
      uStack_88 = 0;
      uStack_90 = 0;
      uStack_a8 = 0;
      local_b0 = 0;
      FUN_10006b740(this + 0x430,&local_b0);
      FUN_10006b7f8(&local_b0);
      uVar3 = glitch::os::Timer::getRealTime();
      *(undefined4 *)(this + 0x414) = uVar3;
      *(int *)(this + 0x418) = *(int *)(this + 0x418) + 1;
      pIVar5 = (INetPacket *)FUN_10006b868((int)local_50 - local_58,0xb20);
      FUN_10006bf9c(pIVar5,CONCAT44(uStack_54,local_58),(int)local_50 - local_58 & 0xffff);
      CClientSession::SendPacket((CClientSession *)this,pIVar5);
      pvVar6 = (void *)CONCAT44(uStack_54,local_58);
    }
    if (pvVar6 != (void *)0x0) {
      operator_delete(pvVar6);
    }
  }
  return bVar1;
}
