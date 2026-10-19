// ==== DoReConnect @ 1000651d0 ====

/* ReconnectMgr::DoReConnect(bool) */

int __thiscall ReconnectMgr::DoReConnect(ReconnectMgr *this,bool param_1)

{
  uint uVar1;
  undefined *puVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  ReconnectMgr *pRVar6;
  ReconnectMgr *pRVar7;
  ReconnectMgr *pRVar8;
  
  this[0xac] = (ReconnectMgr)0x1;
  *(undefined4 *)(this + 0xa8) = 0;
  puVar2 = PTR_s_instance_100f7da70;
  if (this[0xae] == (ReconnectMgr)0x1) {
    CGameSession::SendSelectCharacter
              (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x98));
    pcVar4 = "\t\t!!!RECONNECT MSG: Try resend SelectCharacter";
  }
  else {
    if (param_1) {
      System::GetAppTime();
      puVar2 = PTR_s_instance_100f7da70;
      CClientSession::FiniSession(*(CClientSession **)PTR_s_instance_100f7da70);
      CGameSession::ReconnectSessionInit(*(CGameSession **)puVar2);
      pcVar4 = *(char **)puVar2;
      if (*(int *)(pcVar4 + 0x117a4) == 0) {
        pRVar6 = this + 0x30;
        if ((char)this[0x47] < '\0') {
          pRVar6 = *(ReconnectMgr **)pRVar6;
        }
        uVar5 = (uint)pRVar6;
        uVar1 = *(uint *)(this + 0x94);
      }
      else {
        pRVar6 = this + 0x78;
        if ((char)this[0x8f] < '\0') {
          pRVar6 = *(ReconnectMgr **)pRVar6;
        }
        uVar5 = (uint)pRVar6;
        uVar1 = *(uint *)(this + 0x90);
      }
      pRVar6 = this + 0x48;
      if ((char)this[0x5f] < '\0') {
        pRVar6 = *(ReconnectMgr **)pRVar6;
      }
      CClientSession::InitSession(pcVar4,uVar5,(char *)(ulong)uVar1,(char *)pRVar6);
    }
    else {
      (**(code **)(**(long **)PTR_s_instance_100f7da70 + 0x20))();
      pRVar6 = this + 0x30;
      if ((char)this[0x47] < '\0') {
        pRVar6 = *(ReconnectMgr **)pRVar6;
      }
      pRVar7 = this;
      if ((char)this[0x17] < '\0') {
        pRVar7 = *(ReconnectMgr **)this;
      }
      pRVar8 = this + 0x18;
      if ((char)this[0x2f] < '\0') {
        pRVar8 = *(ReconnectMgr **)pRVar8;
      }
      (**(code **)(**(long **)puVar2 + 0x18))
                (*(long **)puVar2,pRVar6,*(undefined4 *)(this + 0x94),pRVar7,pRVar8);
    }
    this[0xad] = (ReconnectMgr)0x0;
    pcVar4 = "\t\t!!!RECONNECT MSG: Try reconnect";
  }
  iVar3 = _puts(pcVar4);
  return iVar3;
}
