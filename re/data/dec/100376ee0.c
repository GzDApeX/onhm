// ==== onDragged @ 100376ee0 ====

/* CPageAuction::onDragged(char*, gameswf::character const*, int, RenderFX::Cursor const&) */

void __thiscall
CPageAuction::onDragged
          (CPageAuction *this,char *param_1,character *param_2,int param_3,Cursor *param_4)

{
  int iVar1;
  long *plVar2;
  long lVar3;
  
  iVar1 = ScrollCycle::IsIdelState(*(ScrollCycle **)(this + 0x228));
  if ((iVar1 != 0) && (plVar2 = *(long **)(this + 0x3c0), *(int *)((long)plVar2 + 0x264) != 0)) {
    (**(code **)(*plVar2 + 0x40))(plVar2,param_1,param_2,param_3,param_4);
    *(undefined8 *)(this + 0x3b8) = *(undefined8 *)param_4;
    lVar3 = bag_ItemData::GetItem((bag_ItemData *)(*(long *)(this + 0x3c0) + 800));
    if (lVar3 == 0) {
      DlgBase::onDragged((DlgBase *)this,param_1,param_2,param_3,param_4);
    }
    else if ((((int)*(float *)param_4 < *(int *)(this + 0x478)) ||
             ((int)*(float *)(param_4 + 4) < *(int *)(this + 0x47c))) ||
            (*(int *)(this + 0x480) < (int)*(float *)param_4)) {
      *(undefined1 *)(*(long *)(this + 0x428) + 0x103) = 0;
    }
    else {
      *(bool *)(*(long *)(this + 0x428) + 0x103) =
           (int)*(float *)(param_4 + 4) <= *(int *)(this + 0x484);
    }
    if ((*(int *)(this + 0x884) == 1) &&
       ((10.0 <= ABS(*(float *)(this + 0x890) - *(float *)param_4) ||
        (10.0 <= ABS(*(float *)(this + 0x894) - *(float *)(param_4 + 4)))))) {
      *(undefined4 *)(this + 0x884) = 0;
    }
    return;
  }
  ScrollCycle::onDragged(*(ScrollCycle **)(this + 0x228),param_1,param_2,param_3,param_4);
  return;
}
