// ==== PredictMove @ 100135a20 ====

/* Player::PredictMove(MoveInfo&, int, unsigned short) */

void __thiscall Player::PredictMove(Player *this,MoveInfo *param_1,int param_2,ushort param_3)

{
  PushPlayerMovePath(this,param_1,param_3,param_2);
  return;
}
