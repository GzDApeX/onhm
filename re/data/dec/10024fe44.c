// ==== Show @ 10024fe44 ====

/* DlgLeaderBoard::Show(bool) */

void __thiscall DlgLeaderBoard::Show(DlgLeaderBoard *this,bool param_1)

{
  DlgBase::Show((DlgBase *)this,param_1,true);
  Reset(this);
  if (param_1) {
    ShowContent(this);
    return;
  }
  return;
}
