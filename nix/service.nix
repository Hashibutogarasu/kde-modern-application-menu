{
  lib,
  stdenv,
  cmake,
  gettext,
  kdePackages,
}:

stdenv.mkDerivation {
  pname = "modernappmenu-service";
  version = "1.0";

  src = lib.fileset.toSource {
    root = ../service;
    fileset = ../service;
  };

  nativeBuildInputs = [
    cmake
    kdePackages.extra-cmake-modules
    gettext
  ];

  buildInputs = [
    kdePackages.qtbase
    kdePackages.kconfig
    kdePackages.kcoreaddons
    kdePackages.kdbusaddons
    kdePackages.ki18n
    kdePackages.kglobalaccel
    kdePackages.kservice
    kdePackages.kwindowsystem
    kdePackages.kio
    kdePackages.layer-shell-qt
    kdePackages.qtdeclarative
    kdePackages.kirigami
    kdePackages.kitemmodels
    kdePackages.libplasma
    kdePackages.plasma-workspace
  ];

  dontWrapQtApps = true;

  meta = {
    description = "KDED module that routes the Super key to Modern Applications Menu";
    license = lib.licenses.lgpl21Plus;
    platforms = lib.platforms.linux;
  };
}
