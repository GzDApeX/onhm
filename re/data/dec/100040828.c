// ==== HandleConsumedInfo @ 100040828 ====

/* CGameSession::HandleConsumedInfo(int, int, int, int, int, int, int, int, int, int, int, int, int,
   int, int, int) */

void CGameSession::HandleConsumedInfo
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               int param_8,int param_9,int param_10,int param_11,int param_12,int param_13,
               int param_14,int param_15,int param_16)

{
  ulong uVar1;
  ulong uVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  CGameSession *this;
  undefined8 uVar6;
  char *pcVar7;
  size_t sVar8;
  undefined8 ****ppppuVar9;
  CGameSession *pCVar10;
  WebSession *this_00;
  int iVar11;
  int iVar12;
  int in_stack_0000001c;
  int local_184;
  undefined8 local_180;
  undefined8 ***local_170;
  size_t sStack_168;
  undefined8 local_160;
  long local_70;
  
  this = (CGameSession *)(ulong)(uint)param_1;
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (param_3 == 2) {
    if ((0 < *(int *)(this + 0x11774)) && (this[0x1177c] == (CGameSession)0x1)) {
      *(int *)(this + 0x11774) = *(int *)(this + 0x11774) + -1;
      this[0x1177c] = (CGameSession)0x0;
      if (param_2 != 0) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          UnLockUiWhenFinishSubmitLastPurchase(SUB41(param_1,0),true,false,false,0,0,0,0,0);
          return;
        }
        goto LAB_100040d64;
      }
      if ((*(int *)(this + 0x11754) < param_4) ||
         ((param_4 == *(int *)(this + 0x11754) &&
          ((*(int *)(this + 0x11758) < param_5 ||
           ((param_5 == *(int *)(this + 0x11758) && (*(int *)(this + 0x1175c) < param_6)))))))) {
        _printf("CGameSession::HandleConsumedInfo: after submit: year:%d,month:%d,day:%d\n");
        local_180 = CONCAT44(1,param_4);
        iVar12 = param_6;
        local_184 = param_5;
      }
      else {
        local_180 = 0;
        local_184 = 0;
        iVar12 = 0;
      }
      iVar3 = *(int *)(this + 0x1176c);
      if (iVar3 < in_stack_0000001c) {
        _printf("CGameSession::HandleConsumedInfo: after submit: rune stone:%d\n");
        iVar11 = in_stack_0000001c - *(int *)(this + 0x1176c);
      }
      else {
        iVar11 = 0;
      }
      iVar4 = *(int *)(this + 0x11770);
      if (iVar4 < param_13) {
        _printf("CGameSession::HandleConsumedInfo: after submit: gold:%d\n");
      }
      UnLockUiWhenFinishSubmitLastPurchase
                (SUB41(param_1,0),true,SUB81((ulong)local_180 >> 0x20,0),iVar3 < in_stack_0000001c,
                 (uint)(iVar4 < param_13),(int)local_180,local_184,iVar12,iVar11);
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
    }
  }
  else if (param_3 == 1) {
    _printf("LG::CGameSession::HandleConsumedInfo: errCode:%d\n");
    puVar5 = PTR_s_instance_100f7da58;
    if (param_2 == 0) {
      *(int *)(this + 0x11754) = param_4;
      *(int *)(this + 0x11758) = param_5;
      *(int *)(this + 0x1175c) = param_6;
      *(int *)(this + 0x1176c) = in_stack_0000001c;
      *(int *)(this + 0x11770) = param_13;
      _printf(
             "CGameSession::HandleConsumedInfo: current: year:%d,month:%d,day:%d,stone:%d,gold:%d\n"
             );
      ReCreateLobbySession(this,true);
      if ((*(long *)(this + 0x116e8) != 0) && (*(int *)(this + 0x117a4) == 1)) {
        if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
          SendGetLobbyInfo(this,(string *)(this + 0x11860),(string *)(this + 0x11878),
                           (string *)(this + 0x11890));
          return;
        }
        goto LAB_100040d64;
      }
      if ((char)this[0x11877] < '\0') {
        **(undefined1 **)(this + 0x11860) = 0;
        *(undefined8 *)(this + 0x11868) = 0;
      }
      else {
        this[0x11860] = (CGameSession)0x0;
        this[0x11877] = (CGameSession)0x0;
      }
      if ((char)this[0x1188f] < '\0') {
        **(undefined1 **)(this + 0x11878) = 0;
        *(undefined8 *)(this + 0x11880) = 0;
        if (-1 < (char)this[0x118bf]) goto LAB_100040ac0;
LAB_100040ae0:
        **(undefined1 **)(this + 0x118a8) = 0;
        *(undefined8 *)(this + 0x118b0) = 0;
      }
      else {
        this[0x11878] = (CGameSession)0x0;
        this[0x1188f] = (CGameSession)0x0;
        if ((char)this[0x118bf] < '\0') goto LAB_100040ae0;
LAB_100040ac0:
        this[0x118a8] = (CGameSession)0x0;
        this[0x118bf] = (CGameSession)0x0;
      }
      if (*(int *)(this + 0x117a4) == 1) {
        this_00 = *(WebSession **)PTR_s_instance_100f7da58;
        pcVar7 = (char *)Game::GetGLLiveUid(*(Game **)PTR_s_instance_100f7db88);
        sVar8 = _strlen(pcVar7);
        if (0x7ffffffffffffff6 < sVar8) {
LAB_100040d68:
                    /* WARNING: Subroutine does not return */
          FUN_100009bf0();
        }
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pcVar7,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        WebSession::InitGetCharacterList(this_00,(string *)&local_170);
      }
      else if (*(int *)(this + 0x117a4) == 2) {
        pCVar10 = this + 0x658;
        if ((char)this[0x66f] < '\0') {
          pCVar10 = *(CGameSession **)pCVar10;
        }
        sVar8 = _strlen((char *)pCVar10);
        if (0x7ffffffffffffff6 < sVar8) goto LAB_100040d68;
        if (sVar8 < 0x17) {
          local_160 = CONCAT17((char)sVar8,(undefined7)local_160);
          ppppuVar9 = &local_170;
        }
        else {
          uVar1 = (sVar8 & 0x7ffffffffffffff8) + 8;
          uVar2 = 0x19;
          if (uVar1 != 0x18) {
            uVar2 = uVar1;
          }
          ppppuVar9 = operator_new(uVar2);
          local_160 = uVar2 | 0x8000000000000000;
          local_170 = ppppuVar9;
          sStack_168 = sVar8;
        }
        _memmove(ppppuVar9,pCVar10,sVar8);
        *(undefined1 *)((long)ppppuVar9 + sVar8) = 0;
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,
                        (string *)(ulong)*(ushort *)(this + 0x670));
      }
      else {
        local_160 = local_160 & 0xffffffffffffff;
        local_170 = (undefined8 ***)((ulong)local_170 & 0xffffffffffffff00);
        HandleLobbyInfo(param_1,(string *)0x0,(ushort)&local_170,(string *)0x0);
      }
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
    }
    else {
      pCVar10 = *(CGameSession **)PTR_s_instance_100f7da70;
      WebSession::GetWebDomain();
      uVar6 = WebSession::GetWebPort(*(WebSession **)puVar5);
      WebLog(pCVar10,0,param_2,&local_170,uVar6);
      if ((long)local_160 < 0) {
        operator_delete(local_170);
      }
      pcVar7 = (char *)CStringManager::GetString(0x208b);
      _sprintf((char *)&local_170,pcVar7);
      Game::SetWarning(*(Game **)PTR_s_instance_100f7db88,(char *)&local_170,
                       *(long *)(this + 0x116e8) == 0,true,0,false);
    }
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 == local_70) {
    return;
  }
LAB_100040d64:
                    /* WARNING: Subroutine does not return */
  ___stack_chk_fail();
}
