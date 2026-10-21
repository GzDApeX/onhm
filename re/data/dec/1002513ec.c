// ==== ProcessBackKey @ 1002513ec ====

/* DlgLeaderBoard::ProcessBackKey() */

void __thiscall DlgLeaderBoard::ProcessBackKey(DlgLeaderBoard *this)

{
  DlgItemInfo::HideInfo(SUB81(*(undefined8 *)(*(long *)PTR_s_instance_100f7db78 + 800),0),true);
  DlgBase::Show((DlgBase *)this,false,true);
  Reset(this);
  return;
}
