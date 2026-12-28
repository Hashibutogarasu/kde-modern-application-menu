{ overlay }:

{
  config,
  lib,
  pkgs,
  ...
}:

let
  cfg = config.programs.modern-applications-menu;
  inherit (pkgs) modernappmenu-service;
in
{
  options.programs.modern-applications-menu.enable = lib.mkEnableOption "Modern Applications Menu for KDE Plasma";

  config = lib.mkIf cfg.enable {
    nixpkgs.overlays = [ overlay ];

    home.packages = [
      pkgs.modern-applications-menu
      modernappmenu-service
      pkgs.modernappmenuctl
    ];

    home.sessionVariables.QT_PLUGIN_PATH = "${modernappmenu-service}/lib/qt-6/plugins:${pkgs.modern-applications-menu}/lib/qt-6/plugins";
  };
}
