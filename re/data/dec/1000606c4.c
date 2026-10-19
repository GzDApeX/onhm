// ==== HandleScriptString @ 1000606c4 ====

/* CGameSession::HandleScriptString(INetPacket&) */

void __thiscall CGameSession::HandleScriptString(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  int iVar2;
  size_t sVar3;
  undefined8 *****pppppuVar4;
  void *pvVar5;
  char *pcVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong unaff_x20;
  byte unaff_w21;
  ulong uVar10;
  undefined2 local_cb8;
  undefined6 uStack_cb6;
  char local_ca1;
  undefined2 local_ca0;
  undefined1 uStack_c9e;
  undefined5 uStack_c9d;
  char local_c89;
  undefined8 ****local_c88 [2];
  char local_c71;
  undefined8 ****local_c70;
  size_t sStack_c68;
  undefined8 local_c60;
  char acStack_c58 [1024];
  char acStack_858 [2048];
  long local_58;
  
  local_58 = *(long *)PTR____stack_chk_guard_100f7c500;
  if (*(long *)(this + 0x5c0) == 0) goto LAB_100060974;
  uVar9 = *(ulong *)(param_1 + 0x18);
  uVar1 = uVar9 + 4;
  uVar7 = *(ulong *)(param_1 + 0x28);
  if (uVar7 < uVar1) {
    uVar8 = uVar1;
    if (uVar7 < uVar1) goto LAB_100060758;
LAB_100060720:
    uVar10 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar8;
    uVar1 = uVar8 + 4;
    uVar9 = uVar8;
  }
  else {
    unaff_x20 = (ulong)*(uint *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    uVar8 = uVar9 + 8;
    uVar9 = uVar1;
    if (uVar8 <= uVar7) goto LAB_100060720;
LAB_100060758:
    uVar10 = 0;
    uVar1 = uVar8;
  }
  if (uVar1 <= uVar7) {
    iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
    *(ulong *)(param_1 + 0x18) = uVar1;
    unaff_w21 = iVar2 == 1;
  }
  _bzero(acStack_858,0x800);
  iVar2 = CDbStringMgr<String_Script>::GetUtf8String
                    (unaff_x20,acStack_c58,*(undefined4 *)PTR_m_curLang_100f7d608);
  if (iVar2 == 0) goto LAB_100060974;
  if ((unaff_w21 & 1) == 0) {
    pcVar6 = "%s";
LAB_1000607d8:
    _snprintf(acStack_858,0x800,pcVar6);
  }
  else {
    uVar9 = *(ulong *)(param_1 + 0x18);
    uVar1 = uVar9 + 4;
    uVar7 = *(ulong *)(param_1 + 0x28);
    if (uVar7 < uVar1) {
LAB_1000607fc:
      sStack_c68 = 0;
      uVar1 = uVar9 + 2;
      if (uVar7 < uVar1) {
LAB_100060830:
        local_c70 = (undefined8 *****)0x0;
        local_c60 = 0;
      }
      else {
        uVar9 = (ulong)*(ushort *)(*(long *)(param_1 + 0x10) + uVar9);
        *(ulong *)(param_1 + 0x18) = uVar1;
        local_c70 = (undefined8 *****)0x0;
        local_c60 = 0;
        if ((uVar9 == 0) || (uVar7 - uVar1 < uVar9)) goto LAB_100060830;
        pvVar5 = operator_new__(uVar9);
        if (uVar1 + uVar9 <= uVar7) {
          _memcpy(pvVar5,(void *)(*(long *)(param_1 + 0x10) + uVar1),uVar9);
          *(ulong *)(param_1 + 0x18) = uVar1 + uVar9;
        }
        std::string::append((char *)&local_c70,(ulong)pvVar5);
        operator_delete__(pvVar5);
      }
      _snprintf(acStack_858,0x800,acStack_c58);
      if ((long)local_c60 < 0) {
        operator_delete(local_c70);
      }
    }
    else {
      iVar2 = *(int *)(*(long *)(param_1 + 0x10) + uVar9);
      *(ulong *)(param_1 + 0x18) = uVar1;
      if (iVar2 == 1) {
        *(ulong *)(param_1 + 0x18) = uVar9 + 8;
        pcVar6 = acStack_c58;
        goto LAB_1000607d8;
      }
      uVar9 = uVar1;
      if (iVar2 == 0) goto LAB_1000607fc;
    }
  }
  sVar3 = _strlen(acStack_858);
  if (0x7ffffffffffffff6 < sVar3) {
                    /* WARNING: Subroutine does not return */
    FUN_100009bf0();
  }
  if (sVar3 < 0x17) {
    local_c60 = CONCAT17((char)sVar3,(undefined7)local_c60);
    pppppuVar4 = &local_c70;
  }
  else {
    uVar1 = (sVar3 & 0x7ffffffffffffff8) + 8;
    uVar9 = 0x19;
    if (uVar1 != 0x18) {
      uVar9 = uVar1;
    }
    pppppuVar4 = operator_new(uVar9);
    local_c60 = uVar9 | 0x8000000000000000;
    local_c70 = pppppuVar4;
    sStack_c68 = sVar3;
  }
  _memcpy(pppppuVar4,acStack_858,sVar3);
  *(undefined1 *)((long)pppppuVar4 + sVar3) = 0;
  local_c89 = '\x02';
  local_ca0 = 0x6e5c;
  uStack_c9e = 0;
  local_ca1 = '\x01';
  local_cb8 = 10;
  replace((string *)&local_c70,(string *)&local_ca0,(string *)&local_cb8);
  if (local_ca1 < '\0') {
    operator_delete((void *)CONCAT62(uStack_cb6,local_cb8));
  }
  if (local_c89 < '\0') {
    operator_delete((void *)CONCAT53(uStack_c9d,CONCAT12(uStack_c9e,local_ca0)));
  }
  if (*(TextParserImpl **)PTR_s_instance_100f7db10 != (TextParserImpl *)0x0) {
    TextParserImpl::Replace(*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)local_c88);
  }
  ObjectMgr::GetHero(*(ObjectMgr **)PTR_s_instance_100f7dbe0);
  pppppuVar4 = (undefined8 *****)local_c88[0];
  if (-1 < local_c71) {
    pppppuVar4 = local_c88;
  }
  Hero::ReportError(pppppuVar4,(&DAT_100fdb7f0)[uVar10],1,0);
  if (local_c71 < '\0') {
    operator_delete(local_c88[0]);
  }
  if ((long)local_c60 < 0) {
    operator_delete(local_c70);
  }
LAB_100060974:
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_58) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
