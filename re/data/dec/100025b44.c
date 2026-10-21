// ==== HandleQuestListResp @ 100025b44 ====

/* WARNING: Type propagation algorithm not settling */
/* CGameSession::HandleQuestListResp(INetPacket&) */

void __thiscall CGameSession::HandleQuestListResp(CGameSession *this,INetPacket *param_1)

{
  ulong uVar1;
  ulong uVar2;
  char *******pppppppcVar3;
  undefined *puVar4;
  size_t sVar5;
  undefined8 *******pppppppuVar6;
  ulong uVar7;
  ulong uVar8;
  uint uVar9;
  undefined4 uVar10;
  DlgQuestList *this_00;
  uint unaff_w25;
  uint unaff_w26;
  uint local_4a8;
  uint local_4a4;
  undefined8 *******local_4a0;
  size_t sStack_498;
  undefined8 local_490;
  char *******local_488;
  undefined8 uStack_480;
  long local_478;
  char acStack_470 [1024];
  long local_70;
  
  local_70 = *(long *)PTR____stack_chk_guard_100f7c500;
  uVar1 = *(long *)(param_1 + 0x18) + 1;
  if (*(ulong *)(param_1 + 0x28) < uVar1) {
    uVar9 = 0;
  }
  else {
    uVar9 = (uint)*(byte *)(*(long *)(param_1 + 0x10) + *(long *)(param_1 + 0x18));
    *(ulong *)(param_1 + 0x18) = uVar1;
  }
  local_488 = (char *******)0x0;
  uStack_480 = 0;
  local_478 = 0;
  this_00 = *(DlgQuestList **)(*(long *)PTR_s_instance_100f7db78 + 0x3f0);
  DlgQuestList::ClearItem(this_00);
  puVar4 = PTR_m_curLang_100f7d5a8;
  if (uVar9 != 0) {
    uVar10 = 0;
    do {
      uVar8 = *(ulong *)(param_1 + 0x18);
      uVar1 = uVar8 + 4;
      uVar7 = *(ulong *)(param_1 + 0x28);
      if (uVar1 <= uVar7) {
        unaff_w26 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar2 = uVar8 + 8;
        uVar8 = uVar1;
        uVar1 = uVar2;
      }
      uVar2 = uVar1;
      if (uVar1 <= uVar7) {
        unaff_w25 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar2 = uVar1 + 4;
        uVar8 = uVar1;
      }
      uVar1 = uVar2;
      if (uVar2 <= uVar7) {
        local_4a8 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar2;
        uVar1 = uVar2 + 4;
        uVar8 = uVar2;
      }
      if (uVar1 <= uVar7) {
        local_4a4 = *(uint *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar1;
        uVar8 = uVar1;
        uVar1 = uVar1 + 4;
      }
      if (uVar1 <= uVar7) {
        uVar10 = *(undefined4 *)(*(long *)(param_1 + 0x10) + uVar8);
        *(ulong *)(param_1 + 0x18) = uVar1;
      }
      CDbStringMgr<String_Quest>::GetUtf8String(uVar10,acStack_470,*(undefined4 *)puVar4);
      sVar5 = _strlen(acStack_470);
      if (0x7ffffffffffffff6 < sVar5) {
                    /* WARNING: Subroutine does not return */
        FUN_100009bf0();
      }
      if (sVar5 < 0x17) {
        local_490 = CONCAT17((char)sVar5,(undefined7)local_490);
        pppppppuVar6 = &local_4a0;
      }
      else {
        uVar1 = (sVar5 & 0x7ffffffffffffff8) + 8;
        uVar8 = 0x19;
        if (uVar1 != 0x18) {
          uVar8 = uVar1;
        }
        pppppppuVar6 = operator_new(uVar8);
        local_490 = uVar8 | 0x8000000000000000;
        local_4a0 = pppppppuVar6;
        sStack_498 = sVar5;
      }
      _memcpy(pppppppuVar6,acStack_470,sVar5);
      *(undefined1 *)((long)pppppppuVar6 + sVar5) = 0;
      TextParserImpl::Parse
                (*(TextParserImpl **)PTR_s_instance_100f7db10,(string *)&local_4a0,
                 (string *)&local_488);
      _printf("%s [%d]");
      pppppppcVar3 = local_488;
      if (-1 < local_478) {
        pppppppcVar3 = (char *******)&local_488;
      }
      DlgQuestList::AddItem(this_00,unaff_w25,unaff_w26,local_4a8,local_4a4,(char *)pppppppcVar3);
      if ((long)local_490 < 0) {
        operator_delete(local_4a0);
      }
      uVar9 = uVar9 - 1;
    } while (uVar9 != 0);
  }
  DlgQuestList::UpdateItem(this_00);
  if (local_478 < 0) {
    operator_delete(local_488);
  }
  if (*(long *)PTR____stack_chk_guard_100f7c500 != local_70) {
                    /* WARNING: Subroutine does not return */
    ___stack_chk_fail();
  }
  return;
}
