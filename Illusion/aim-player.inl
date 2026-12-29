inline double aimPlayerFrom(const StageSnapshot& player, const double& x, const double& y) {
    return atan2(player.y - y, player.x - x);
}
