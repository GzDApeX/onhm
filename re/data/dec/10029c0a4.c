// ==== MsgBoxCallback @ 10029c0a4 ====

/* DlgQuestLog::MsgBoxCallback(void*) */

void __thiscall DlgQuestLog::MsgBoxCallback(DlgQuestLog *this,void *param_1)

{
  int iVar1;
  ulonglong uVar2;
  uint uVar3;
  bool bVar4;
  CGameSession *this_00;
  long lVar5;
  
  iVar1 = *(int *)param_1;
  if (iVar1 == 0x44) {
    this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
    uVar2 = *(ulonglong *)(this + 0x1488);
    uVar3 = *(uint *)(this + 0x1480);
    bVar4 = false;
  }
  else {
    if (iVar1 != 0x22) {
      if (iVar1 == 2) {
        if ((*(uint *)(this + 0x147c) < 0x14) &&
           (lVar5 = *(long *)(this + (ulong)*(uint *)(this + 0x147c) * 8 + 0x13c8), lVar5 != 0)) {
          _ResetAnim(this);
          *(undefined1 *)(*(long *)(this + 0x2a8) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + 0x2b0) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + 0x2b8) + 0x103) = 1;
          *(undefined1 *)(*(long *)(this + 0x2c0) + 0x103) = 1;
          this[0x2e8] = (DlgQuestLog)0x0;
          *(undefined1 *)(*(long *)(this + 0x300) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + 0x308) + 0x103) = 0;
          *(undefined1 *)(*(long *)(this + 0x310) + 0x103) = 1;
          *(undefined1 *)(*(long *)(this + 0x318) + 0x103) = 1;
          this[0x340] = (DlgQuestLog)0x0;
          CGameSession::SendDestroyQuest
                    (*(CGameSession **)PTR_s_instance_100f7da70,*(uint *)(lVar5 + 200),
                     *(uint *)(lVar5 + 0xc));
        }
        (**(code **)(**(long **)(this + 0x18) + 0xa8))(*(long **)(this + 0x18));
        (**(code **)(**(long **)(this + 0x18) + 0x48))
                  ((float)*(int *)(this + 0x1474) * 6.0 +
                   *(float *)(this + 0x1468) * (float)*(int *)(this + 0x1474));
      }
      goto LAB_10029c1e0;
    }
    this_00 = *(CGameSession **)PTR_s_instance_100f7da70;
    uVar2 = *(ulonglong *)(this + 0x1488);
    uVar3 = *(uint *)(this + 0x1480);
    bVar4 = true;
  }
  CGameSession::SendAcceptShareQuest(this_00,uVar2,uVar3,bVar4);
LAB_10029c1e0:
  *(undefined4 *)param_1 = 0x68;
  return;
}
