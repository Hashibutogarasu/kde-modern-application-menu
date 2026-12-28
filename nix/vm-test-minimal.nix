{ pkgs, nixosModule }:

pkgs.testers.runNixOSTest {
  name = "modernappmenu-super-key";

  nodes.machine =
    { pkgs, ... }:
    {
      imports = [ nixosModule ];

      programs.modern-applications-menu.enable = true;

      environment.systemPackages = [ pkgs.kdePackages.kded ];
      environment.pathsToLink = [ "/lib/qt-6" ];
      environment.variables.QT_QPA_PLATFORM = "offscreen";
      environment.variables.QT_PLUGIN_PATH = "/run/current-system/sw/lib/qt-6/plugins";

      users.users.alice = {
        isNormalUser = true;
        uid = 1000;
      };

      virtualisation.memorySize = 1024;
    };

  testScript = ''
    session_test = "${pkgs.modernappmenu-service}/libexec/session_test"
    count_call = "busctl --user call org.kde.kded6 /modules/modernappmenu com.karasu256.modernappmenu activationCount"
    super_key = "busctl --user call org.kde.kded6 /modules/modernappmenu com.karasu256.modernappmenu activate"

    def alice(command):
        return f"su - alice -c 'XDG_RUNTIME_DIR=/run/user/1000 DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1000/bus {command}'"

    machine.succeed("loginctl enable-linger alice")
    machine.wait_for_unit("user@1000.service")
    machine.succeed(alice("systemctl --user set-environment QT_QPA_PLATFORM=offscreen QT_PLUGIN_PATH=/run/current-system/sw/lib/qt-6/plugins"))
    machine.wait_until_succeeds(alice("modernappmenuctl status | grep -q true"))

    with subtest("Super key is routed to Modern Applications Menu"):
        machine.succeed(alice(f"{session_test} superKeyPointsToModernAppMenu"))
        machine.succeed(alice(f"{count_call} | grep -q \"i 0\""))
        machine.succeed(alice(super_key))
        machine.succeed(alice(f"{count_call} | grep -q \"i 1\""))

    with subtest("Stopping from the context menu action restores the KDE launcher"):
        machine.succeed(alice("modernappmenuctl disable"))
        machine.succeed(alice("modernappmenuctl status | grep -q false"))
        machine.succeed(alice(f"{session_test} superKeyIsBackToTheKdeLauncher"))
        machine.fail(alice(count_call))

    with subtest("Starting from the context menu action routes the Super key again"):
        machine.succeed(alice("modernappmenuctl enable"))
        machine.succeed(alice("modernappmenuctl status | grep -q true"))
        machine.succeed(alice(f"{session_test} superKeyPointsToModernAppMenu"))
  '';
}
