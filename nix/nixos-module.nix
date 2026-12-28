{
  overlay,
  applyOverlay ? true,
}:

{
  config,
  lib,
  pkgs,
  ...
}:

let
  cfg = config.programs.modern-applications-menu;
in
{
  options.programs.modern-applications-menu.enable = lib.mkEnableOption "Modern Applications Menu for KDE Plasma";

  config = lib.mkIf cfg.enable {
    nixpkgs.overlays = lib.mkIf applyOverlay [ overlay ];

    environment.systemPackages = [
      pkgs.modern-applications-menu
      pkgs.modernappmenu-service
      pkgs.modernappmenuctl
    ];
  };
}
