{ lib, ctl }:

let
  controller = builtins.replaceStrings [ "@ctl@" ] [ "${ctl}/bin/modernappmenuctl" ] (
    builtins.readFile ./kickoff/controller.qml
  );
  action = builtins.readFile ./kickoff/action.qml;
in
''
  substituteInPlace applets/kickoff/main.qml \
    --replace-fail ${lib.escapeShellArg "import org.kde.kirigami as Kirigami"} \
      ${lib.escapeShellArg "import org.kde.kirigami as Kirigami\nimport org.kde.plasma.plasma5support as P5Support"} \
    --replace-fail ${lib.escapeShellArg "    Plasmoid.contextualActions: ["} \
      ${lib.escapeShellArg "${controller}    Plasmoid.contextualActions: [\n${action}"}
''
