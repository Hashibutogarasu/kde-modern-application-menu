{ pkgs, nixosModule }:

pkgs.testers.runNixOSTest {
  name = "modernappmenu-super-key-plasma";

  nodes.machine =
    { pkgs, ... }:
    {
      imports = [ nixosModule ];

      programs.modern-applications-menu.enable = true;

      services.displayManager.sddm.enable = true;
      services.displayManager.sddm.wayland.enable = true;
      services.displayManager.defaultSession = "plasma";
      services.desktopManager.plasma6.enable = true;
      services.displayManager.autoLogin = {
        enable = true;
        user = "alice";
      };

      environment.plasma6.excludePackages = with pkgs.kdePackages; [
        elisa
        gwenview
        okular
        kate
        khelpcenter
        dolphin
        baloo
        konsole
        spectacle
        ark
      ];

      users.users.alice = {
        isNormalUser = true;
        uid = 1000;
        password = "alice";
      };

      virtualisation.memorySize = 3072;
      virtualisation.cores = 2;
    };

  testScript = ''
    session_test = "${pkgs.modernappmenu-service}/libexec/session_test"
    count_call = "busctl --user call org.kde.kded6 /modules/modernappmenu com.karasu256.modernappmenu activationCount"

    replace_launcher = """var panel = panels()[0];
    panel.widgets("org.kde.plasma.kickoff").forEach(function (widget) { widget.remove(); });
    panel.addWidget("com.karasu256.modernappmenu");
    """

    def alice(command):
        return f"su - alice -c 'XDG_RUNTIME_DIR=/run/user/1000 DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1000/bus {command}'"

    machine.wait_for_unit("graphical.target")
    machine.wait_until_succeeds("pgrep -u alice plasmashell")
    machine.wait_until_succeeds(alice("modernappmenuctl status | grep -q true"))

    with subtest("Super key is routed to Modern Applications Menu"):
        machine.wait_until_succeeds(alice(f"{session_test} superKeyPointsToModernAppMenu"))
        machine.wait_until_succeeds(alice(f"{count_call} | grep -q \"i 0\""))
        machine.succeed("cat > /tmp/replace-launcher.js <<'EOF'\n" + replace_launcher + "EOF\nchmod a+r /tmp/replace-launcher.js")
        machine.succeed(alice("busctl --user call org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell evaluateScript s \"$(cat /tmp/replace-launcher.js)\""))
        machine.sleep(3)
        machine.send_key("meta_l")
        machine.wait_until_succeeds(alice(f"{count_call} | grep -q \"i 1\""))
        machine.wait_until_succeeds(alice("busctl --user call org.kde.kded6 /modules/modernappmenu com.karasu256.modernappmenu menuVisible | grep -q \"b true\""))

    with subtest("Stopping from the Kickoff context menu action restores the KDE launcher"):
        machine.succeed(alice("modernappmenuctl disable"))
        machine.wait_until_succeeds(alice("modernappmenuctl status | grep -q false"))
        machine.wait_until_succeeds(alice(f"{session_test} superKeyIsBackToTheKdeLauncher"))
        machine.send_key("meta_l")
        machine.fail(alice(count_call))

    with subtest("Starting from the Kickoff context menu action routes the Super key again"):
        machine.succeed(alice("modernappmenuctl enable"))
        machine.wait_until_succeeds(alice("modernappmenuctl status | grep -q true"))
        machine.wait_until_succeeds(alice(f"{session_test} superKeyPointsToModernAppMenu"))
  '';
}
