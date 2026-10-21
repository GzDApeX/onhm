// ==== Init @ 100333d48 ====

/* Guild_UI::gud_TextEditButton::Init(BaseMenu*, gameswf::character*, bool, bool, unsigned int) */

void __thiscall
Guild_UI::gud_TextEditButton::Init
          (gud_TextEditButton *this,BaseMenu *param_1,character *param_2,bool param_3,bool param_4,
          uint param_5)

{
  int iVar1;
  long *plVar2;
  float *pfVar3;
  CCustomEditBox *this_00;
  int *piVar4;
  long lVar5;
  character *this_01;
  float fVar6;
  float fVar7;
  float local_78;
  float local_74;
  float local_70;
  float fStack_6c;
  float local_68;
  float fStack_64;
  
  *(BaseMenu **)(this + 0x20) = param_1;
  *(character **)(this + 0x30) = param_2;
  plVar2 = (long *)RenderFX::Find(*(RenderFX **)(param_1 + 0x20),"text",param_2);
  *(long **)(this + 0x28) = plVar2;
  *(uint *)(this + 0x58) = param_5;
  this_01 = (character *)plVar2[0xf];
  if (this_01 != (character *)0x0) {
    piVar4 = (int *)plVar2[0xe];
    if ((*(byte *)(piVar4 + 1) & 1) == 0) {
      iVar1 = *piVar4;
      *piVar4 = iVar1 + -1;
      if (iVar1 + -1 == 0) {
        gameswf::free_internal(piVar4,0);
      }
      plVar2[0xe] = 0;
      plVar2[0xf] = 0;
    }
    else {
      (**(code **)(*plVar2 + 0x260))(plVar2,&local_70);
      pfVar3 = (float *)gameswf::character::get_world_matrix(this_01);
      local_78 = pfVar3[2] + local_68 * pfVar3[1] + local_70 * *pfVar3;
      local_74 = pfVar3[5] + local_68 * pfVar3[4] + local_70 * pfVar3[3];
      gameswf::point::twips_to_pixels((point *)&local_78);
      local_78 = _scaling_X * local_78;
      iVar1 = _IsDevice_iPad();
      fVar6 = _scaling_X;
      if (iVar1 == 0) {
        fVar6 = _scaling_Y;
      }
      local_74 = local_74 * fVar6;
      fVar6 = ((fStack_6c - local_70) / 20.0) * _scaling_X;
      iVar1 = _IsDevice_iPad();
      pfVar3 = &_scaling_X;
      if (iVar1 == 0) {
        pfVar3 = &_scaling_Y;
      }
      fVar7 = ((fStack_64 - local_68) / 20.0) * *pfVar3;
      iVar1 = _IsDevice_iPad();
      pfVar3 = &_scaling_X;
      if (iVar1 == 0) {
        pfVar3 = &_scaling_Y;
      }
      if (fVar7 < *pfVar3 * 32.0) {
        iVar1 = _IsDevice_iPad();
        pfVar3 = &_scaling_X;
        if (iVar1 == 0) {
          pfVar3 = &_scaling_Y;
        }
        fVar7 = *pfVar3 * 32.0;
      }
      this_00 = operator_new(0x260);
      CCustomEditBox::CCustomEditBox
                (this_00,(int)local_78,(int)local_74,(int)fVar6,(int)fVar7,param_3,param_4);
      *(CCustomEditBox **)(this + 0x38) = this_00;
      CCustomControl::SetActive((CCustomControl *)this_00,false);
      lVar5 = *(long *)(this + 0x38);
      *(undefined4 *)(lVar5 + 0x1c) = 0x32;
      *(undefined1 *)(lVar5 + 0x20) = 0;
    }
  }
  return;
}
