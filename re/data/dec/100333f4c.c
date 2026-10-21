// ==== LocateEditBox @ 100333f4c ====

/* Guild_UI::gud_TextEditButton::LocateEditBox() */

void __thiscall Guild_UI::gud_TextEditButton::LocateEditBox(gud_TextEditButton *this)

{
  int iVar1;
  float *pfVar2;
  int *piVar3;
  long *plVar4;
  character *this_00;
  float fVar5;
  float fVar6;
  float local_68;
  float local_64;
  float local_60;
  float fStack_5c;
  float local_58;
  float fStack_54;
  
  plVar4 = *(long **)(this + 0x28);
  if (((plVar4 != (long *)0x0) && (*(long *)(this + 0x38) != 0)) &&
     (this_00 = (character *)plVar4[0xf], this_00 != (character *)0x0)) {
    piVar3 = (int *)plVar4[0xe];
    if ((*(byte *)(piVar3 + 1) & 1) == 0) {
      iVar1 = *piVar3;
      *piVar3 = iVar1 + -1;
      if (iVar1 + -1 == 0) {
        gameswf::free_internal(piVar3,0);
      }
      plVar4[0xe] = 0;
      plVar4[0xf] = 0;
    }
    else {
      (**(code **)(*plVar4 + 0x260))(plVar4,&local_60);
      pfVar2 = (float *)gameswf::character::get_world_matrix(this_00);
      local_68 = pfVar2[2] + local_58 * pfVar2[1] + local_60 * *pfVar2;
      local_64 = pfVar2[5] + local_58 * pfVar2[4] + local_60 * pfVar2[3];
      gameswf::point::twips_to_pixels((point *)&local_68);
      local_68 = _scaling_X * local_68;
      iVar1 = _IsDevice_iPad();
      fVar5 = _scaling_X;
      if (iVar1 == 0) {
        fVar5 = _scaling_Y;
      }
      local_64 = local_64 * fVar5;
      fVar5 = ((fStack_5c - local_60) / 20.0) * _scaling_X;
      iVar1 = _IsDevice_iPad();
      pfVar2 = &_scaling_X;
      if (iVar1 == 0) {
        pfVar2 = &_scaling_Y;
      }
      fVar6 = ((fStack_54 - local_58) / 20.0) * *pfVar2;
      iVar1 = _IsDevice_iPad();
      pfVar2 = &_scaling_X;
      if (iVar1 == 0) {
        pfVar2 = &_scaling_Y;
      }
      if (fVar6 < *pfVar2 * 32.0) {
        iVar1 = _IsDevice_iPad();
        pfVar2 = &_scaling_X;
        if (iVar1 == 0) {
          pfVar2 = &_scaling_Y;
        }
        fVar6 = *pfVar2 * 32.0;
      }
      CCustomControl::Relocate
                (*(CCustomControl **)(this + 0x38),(int)local_68,(int)local_64,(int)fVar5,(int)fVar6
                 ,false);
    }
  }
  return;
}
