// ==== ShowMsgBox @ 1003919f8 ====

/* CRandDungeon::ShowMsgBox(e_msgType_dungeon, bool) */

void __thiscall CRandDungeon::ShowMsgBox(CRandDungeon *this,int param_2,uint param_3)

{
  undefined *puVar1;
  int iVar2;
  undefined8 *puVar3;
  ulong uVar4;
  undefined8 uVar5;
  code *UNRECOVERED_JUMPTABLE;
  undefined4 uVar6;
  long *plVar7;
  DlgMsgBox *this_00;
  long lVar8;
  
  puVar1 = PTR_s_instance_100f7db78;
  lVar8 = *(long *)PTR_s_instance_100f7db78;
  if (lVar8 == 0) {
    return;
  }
  if (param_2 == 4) {
    plVar7 = *(long **)(lVar8 + 0x570);
    if (plVar7 == (long *)0x0) {
      return;
    }
    if (param_3 == 0) {
      iVar2 = (**(code **)(*plVar7 + 0xa0))(plVar7);
      if (iVar2 == 0) {
        return;
      }
      *(undefined4 *)(this + 0x68) = 0xffffffff;
LAB_100391c10:
      UNRECOVERED_JUMPTABLE = *(code **)(*plVar7 + 0x88);
      uVar5 = 0;
      goto LAB_100391c20;
    }
    uVar6 = 4;
  }
  else {
    plVar7 = *(long **)(lVar8 + 0x3c0);
    if (param_2 == 3) {
      if (plVar7 == (long *)0x0) {
        return;
      }
      if ((param_3 & 1) == 0) {
        if (*(int *)(this + 0x68) != 3) {
          return;
        }
        *(undefined4 *)(this + 0x68) = 0xffffffff;
        goto LAB_100391c10;
      }
      if (*(int *)this != 0) {
        return;
      }
      uVar6 = 3;
    }
    else {
      if ((param_3 & 1) == 0) {
        if (param_2 == -1) {
          return;
        }
        if (param_2 == 5) {
          if (plVar7 != (long *)0x0) {
            uVar4 = (**(code **)(*plVar7 + 0xa0))(plVar7);
            if ((uVar4 & 1) != 0) goto LAB_100391c70;
            lVar8 = *(long *)puVar1;
          }
          plVar7 = *(long **)(lVar8 + 0x578);
          if (plVar7 != (long *)0x0) {
            (**(code **)(*plVar7 + 0x88))(plVar7,0,1);
            lVar8 = *(long *)puVar1;
          }
          plVar7 = *(long **)(lVar8 + 0x570);
          if (plVar7 != (long *)0x0) {
            (**(code **)(*plVar7 + 0x88))(plVar7,0,1);
          }
        }
        else if (((*(int *)(this + 0x68) == 1) && (plVar7 != (long *)0x0)) &&
                (iVar2 = (**(code **)(*plVar7 + 0xa0))(plVar7), iVar2 != 0)) {
LAB_100391c70:
          (**(code **)(*plVar7 + 0x88))(plVar7,0,1);
          goto LAB_100391cdc;
        }
        this_00 = *(DlgMsgBox **)(*(long *)puVar1 + 0x3d0);
        if (this_00 == (DlgMsgBox *)0x0) {
          return;
        }
        iVar2 = (**(code **)(*(long *)this_00 + 0xa0))(this_00);
        if (iVar2 == 0) {
          return;
        }
        if ((param_2 != 5) && (*(int *)(this + 0x68) != param_2)) {
          return;
        }
        DlgMsgBox::CancelMsg(this_00,this);
LAB_100391cdc:
        *(undefined4 *)(this + 0x68) = 0xffffffff;
        return;
      }
      if (param_2 == 2) {
        if (*(int *)this != 3) {
          return;
        }
        puVar3 = operator_new(0x20);
        *puVar3 = &PTR_FUN_100e92578;
        puVar3[1] = MsgBoxCallback;
        puVar3[2] = 0;
        puVar3[3] = this;
        lVar8 = *(long *)(lVar8 + 0x3d0);
        if (lVar8 == 0) {
          return;
        }
        uVar5 = CStringManager::GetString(0x70a);
        DlgMsgBox::ShowMsg(lVar8,uVar5,puVar3,6,2,0,0,1,1,"","",0,0x10,DAT_100ff0d40,DAT_100ff0d40,0
                          );
        *(undefined4 *)(this + 0x68) = 2;
        return;
      }
      if (param_2 != 1) {
        if (param_2 != 0) {
          return;
        }
        if (*(int *)this != 1) {
          return;
        }
        puVar3 = operator_new(0x20);
        *puVar3 = &PTR_FUN_100e92578;
        puVar3[1] = MsgBoxCallback;
        puVar3[2] = 0;
        puVar3[3] = this;
        lVar8 = *(long *)(lVar8 + 0x3d0);
        if (lVar8 == 0) {
          return;
        }
        uVar5 = CStringManager::GetString(0x70a);
        DlgMsgBox::ShowMsg(lVar8,uVar5,puVar3,6,2,0,0,1,1,"","",0,0x10,DAT_100ff0d40,DAT_100ff0d40,0
                          );
        *(undefined4 *)(this + 0x68) = 0;
        return;
      }
      if (*(int *)this != 2) {
        return;
      }
      uVar6 = 1;
    }
  }
  *(undefined4 *)(this + 0x68) = uVar6;
  UNRECOVERED_JUMPTABLE = *(code **)(*plVar7 + 0x88);
  uVar5 = 1;
LAB_100391c20:
                    /* WARNING: Could not recover jumptable at 0x000100391c34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)(plVar7,uVar5,1);
  return;
}
