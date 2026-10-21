// ==== SendGetLobbyInfo @ 10003e820 ====

/* CGameSession::SendGetLobbyInfo(std::string const&, std::string const&, std::string const&) */

void __thiscall
CGameSession::SendGetLobbyInfo(CGameSession *this,string *param_1,string *param_2,string *param_3)

{
  string *this_00;
  string *psVar1;
  size_t sVar2;
  CGameSession *pCVar3;
  string *psVar4;
  ulong uVar5;
  CGameSession CVar6;
  string sVar7;
  ulong uVar8;
  int iVar9;
  char *pcVar10;
  size_t sVar11;
  undefined8 *****pppppuVar12;
  ulong uVar13;
  WebSession *this_01;
  undefined8 ****local_68;
  size_t sStack_60;
  undefined8 local_58;
  
  this_00 = (string *)(this + 0x11860);
  uVar13 = (ulong)(char)this[0x11877];
  if ((long)uVar13 < 0) {
    if (*(long *)(this + 0x11868) != 0) goto LAB_10003e874;
LAB_10003e8b8:
    CVar6 = this[0x118a7];
    sVar11 = *(size_t *)(this + 0x11898);
    if (-1 < (char)CVar6) {
      sVar11 = (ulong)(byte)CVar6;
    }
    sVar7 = param_3[0x17];
    sVar2 = *(size_t *)(param_3 + 8);
    if (-1 < (char)sVar7) {
      sVar2 = (ulong)(byte)sVar7;
    }
    if (sVar11 == sVar2) {
      pCVar3 = *(CGameSession **)(this + 0x11890);
      if (-1 < (char)CVar6) {
        pCVar3 = this + 0x11890;
      }
      psVar4 = *(string **)param_3;
      if (-1 < (char)sVar7) {
        psVar4 = param_3;
      }
      iVar9 = _memcmp(pCVar3,psVar4,sVar11);
      if (iVar9 == 0) goto LAB_10003e918;
    }
  }
  else {
    if (uVar13 == 0) goto LAB_10003e8b8;
LAB_10003e874:
    psVar4 = *(string **)param_1;
    uVar5 = *(ulong *)(param_1 + 8);
    if (-1 < (char)param_1[0x17]) {
      psVar4 = param_1;
      uVar5 = (ulong)(byte)param_1[0x17];
    }
    psVar1 = *(string **)(this + 0x11860);
    uVar8 = *(ulong *)(this + 0x11868);
    if (-1 < (char)this[0x11877]) {
      psVar1 = this_00;
      uVar8 = uVar13;
    }
    sVar11 = uVar8;
    if (uVar5 <= uVar8) {
      sVar11 = uVar5;
    }
    iVar9 = _memcmp(psVar4,psVar1,sVar11);
    if (uVar5 == uVar8 && iVar9 == 0) goto LAB_10003e8b8;
  }
  ReCreateLobbySession(this,true);
LAB_10003e918:
  this[0x11721] = (CGameSession)0x1;
  std::string::operator=(this_00,param_1);
  std::string::operator=((string *)(this + 0x11878),param_2);
  std::string::operator=((string *)(this + 0x11890),param_3);
  this_01 = *(WebSession **)PTR_s_instance_100f7da58;
  pcVar10 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
  sVar11 = _strlen(pcVar10);
  if (0x7ffffffffffffff6 < sVar11) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar11 < 0x17) {
    local_58 = CONCAT17((char)sVar11,(undefined7)local_58);
    pppppuVar12 = &local_68;
  }
  else {
    uVar13 = (sVar11 & 0x7ffffffffffffff8) + 8;
    uVar5 = 0x19;
    if (uVar13 != 0x18) {
      uVar5 = uVar13;
    }
    pppppuVar12 = operator_new(uVar5);
    local_58 = uVar5 | 0x8000000000000000;
    local_68 = pppppuVar12;
    sStack_60 = sVar11;
  }
  _memmove(pppppuVar12,pcVar10,sVar11);
  *(undefined1 *)((long)pppppuVar12 + sVar11) = 0;
  WebSession::InitGetLobbyInfo(this_01,(string *)&local_68,this_00,param_3);
  if ((long)local_58 < 0) {
    operator_delete(local_68);
  }
  return;
}
