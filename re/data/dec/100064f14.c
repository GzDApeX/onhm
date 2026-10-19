// ==== Update @ 100064f14 ====

/* ReconnectMgr::Update(int) */

IGM * ReconnectMgr::Update(int param_1)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  uint uVar4;
  ReconnectMgr *this;
  IGM *this_00;
  IGM *extraout_x0;
  char *pcVar5;
  ReconnectMgr *pRVar6;
  ReconnectMgr *pRVar7;
  ReconnectMgr *pRVar8;
  undefined4 uVar9;
  long lVar10;
  undefined1 local_38;
  undefined7 uStack_37;
  char local_21;
  
  this = (ReconnectMgr *)(ulong)(uint)param_1;
  if (*(int *)(this + 0xb0) == 2) {
    uVar9 = 1;
LAB_100064f54:
    *(undefined4 *)(this + 0xb0) = uVar9;
  }
  else if (*(int *)(this + 0xb0) == 1) {
    DoReConnect(this,true);
    uVar9 = 3;
    goto LAB_100064f54;
  }
  iVar3 = System::GetAppTime();
  iVar1 = iVar3 - *(int *)(this + 0xb4);
  *(int *)(this + 0xb4) = iVar3;
  if (this[0xae] == (ReconnectMgr)0x1) {
    iVar3 = *(int *)(this + 0xb8);
    *(int *)(this + 0xb8) = iVar3 + iVar1;
    if (20000 < (uint)(iVar3 + iVar1)) {
      this[0xae] = (ReconnectMgr)0x0;
      *(undefined4 *)(this + 0xb8) = 0;
      lVar10 = *(long *)(*(long *)PTR_s_instance_100f7db88 + 0x178);
      if ((lVar10 != 0) && (*(char *)(lVar10 + 0x7fc) == '\x01')) {
        *(undefined1 *)(lVar10 + 0x868) = 1;
      }
      _printf("\t\t!!!RECONNECT MSG: Net False ERROR: %d\n");
      this[0xac] = (ReconnectMgr)0x0;
      *(undefined4 *)(this + 0xa4) = 0;
      (**(code **)(**(long **)PTR_s_instance_100f7da70 + 0x20))();
      if (this[0xae] != (ReconnectMgr)0x1) goto LAB_100065000;
    }
    uVar4 = *(uint *)(this + 0xa0);
  }
  else {
LAB_100065000:
    uVar4 = *(int *)(this + 0xa0) + iVar1;
    *(uint *)(this + 0xa0) = uVar4;
  }
  if (uVar4 < 0xea61) {
    this_00 = *(IGM **)(*(long *)PTR_s_instance_100f7db88 + 0x178);
    if ((this_00 != (IGM *)0x0) && (this_00[0x7fc] == (IGM)0x1)) {
      this_00 = (IGM *)IGM::SetReconnectMsg
                                 (this_00,(-uVar4 - 0x15a0 >> 3 & 0x1fff) / 0x7d,true,false);
    }
    if (this[0xac] == (ReconnectMgr)0x1) {
      if ((((byte)this[0xad] & 1) == 0) &&
         (iVar3 = *(int *)(this + 0xa8), *(int *)(this + 0xa8) = iVar3 + iVar1,
         20000 < (uint)(iVar3 + iVar1))) {
LAB_100065110:
        this[0xac] = (ReconnectMgr)0x1;
        *(undefined4 *)(this + 0xa8) = 0;
        puVar2 = PTR_s_instance_100f7da70;
        if (this[0xae] == (ReconnectMgr)0x1) {
          CGameSession::SendSelectCharacter
                    (*(CGameSession **)PTR_s_instance_100f7da70,*(ulonglong *)(this + 0x98));
          pcVar5 = "\t\t!!!RECONNECT MSG: Try resend SelectCharacter";
        }
        else {
          (**(code **)(*(long *)*(CGameSession **)PTR_s_instance_100f7da70 + 0x20))();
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
          this[0xad] = (ReconnectMgr)0x0;
          pcVar5 = "\t\t!!!RECONNECT MSG: Try reconnect";
        }
        uVar4 = _puts(pcVar5);
        return (IGM *)(ulong)uVar4;
      }
    }
    else {
      iVar3 = *(int *)(this + 0xa4);
      *(int *)(this + 0xa4) = iVar3 + iVar1;
      if (5000 < (uint)(iVar3 + iVar1)) goto LAB_100065110;
    }
  }
  else {
    _puts("\t\t!!!RECONNECT MSG: Beyond limit back to login window");
    Game::SetLogout(*(Game **)PTR_s_instance_100f7db88);
    puVar2 = PTR_s_instance_100f7da70;
    CGameSession::DropReconnectMgr(*(CGameSession **)PTR_s_instance_100f7da70);
    local_21 = '\0';
    local_38 = 0;
    this_00 = (IGM *)CGameSession::WebLog(*(CGameSession **)puVar2,3,1,&local_38,0);
    if (local_21 < '\0') {
      operator_delete((void *)CONCAT71(uStack_37,local_38));
      this_00 = extraout_x0;
    }
  }
  return this_00;
}
