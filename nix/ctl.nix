{
  writeShellApplication,
  systemd,
  gnugrep,
}:

writeShellApplication {
  name = "modernappmenuctl";

  runtimeInputs = [
    systemd
    gnugrep
  ];

  text = ''
    kded() {
      busctl --user call org.kde.kded6 /kded org.kde.kded6 "$@"
    }

    case "''${1:-}" in
      status)
        if kded loadedModules | grep -q '"modernappmenu"'; then
          printf 'true\n'
        else
          printf 'false\n'
        fi
        ;;
      enable)
        kded setModuleAutoloading sb modernappmenu true
        kded loadModule s modernappmenu
        ;;
      disable)
        kded setModuleAutoloading sb modernappmenu false
        kded unloadModule s modernappmenu
        ;;
      *)
        printf 'usage: modernappmenuctl status|enable|disable\n' >&2
        exit 2
        ;;
    esac
  '';
}
