{
  lib,
  stdenv,
  cmake,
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
  ];

  buildInputs = [
    kdePackages.qtbase
    kdePackages.qtdeclarative
    kdePackages.kconfig
    kdePackages.libplasma
  ];

  dontWrapQtApps = true;

  doCheck = true;

  meta = {
    description = "Modern Applications Menu - a KDE Plasma 6 applet";
    license = lib.licenses.lgpl21Plus;
    platforms = lib.platforms.linux;
  };
}
