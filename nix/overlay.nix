{ patchKickoff }:

final: prev:

{
  modern-applications-menu = final.callPackage ./plasmoid.nix { };
  modernappmenu-service = final.callPackage ./service.nix { };
  modernappmenuctl = final.callPackage ./ctl.nix { };

  kickoffPatch = import ./kickoff-patch.nix {
    inherit (final) lib;
    ctl = final.modernappmenuctl;
  };

  kdePackages =
    if patchKickoff then
      prev.kdePackages.overrideScope (
        _: kprev: {
          plasma-desktop = kprev.plasma-desktop.overrideAttrs (old: {
            postPatch = (old.postPatch or "") + final.kickoffPatch;
          });
        }
      )
    else
      prev.kdePackages;
}
