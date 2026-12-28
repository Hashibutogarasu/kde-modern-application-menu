{
  lib,
  stdenv,
  cmake,
  gettext,
  kdePackages,
}:

stdenv.mkDerivation {
  pname = "modern-applications-menu";
  version = "1.0";

  src = lib.fileset.toSource {
    root = ../plasmoid;
    fileset = ../plasmoid;
  };

  nativeBuildInputs = [
    cmake
    kdePackages.extra-cmake-modules
    gettext
  ];

  buildInputs = [
    kdePackages.qtbase
    kdePackages.qtdeclarative
    kdePackages.qtsvg
    kdePackages.kconfig
    kdePackages.kpackage
    kdePackages.kcoreaddons
    kdePackages.ki18n
    kdePackages.kio
    kdePackages.kservice
    kdePackages.ksvg
    kdePackages.kitemmodels
    kdePackages.kirigami
    kdePackages.plasma-activities
    kdePackages.libplasma
  ];

  cmakeFlags = [
    "-DICON_DATA_DIR=${kdePackages.breeze-icons}/share"
    "-DSVG_PLUGIN_DIR=${kdePackages.qtsvg.out}/lib/qt-6/plugins"
  ];

  dontWrapQtApps = true;

  meta = {
    description = "Modern Applications Menu - a KDE Plasma 6 applet";
    license = lib.licenses.lgpl21Plus;
    platforms = lib.platforms.linux;
  };
}
