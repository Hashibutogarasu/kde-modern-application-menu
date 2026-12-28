{
  description = "Modern Applications Menu - a KDE Plasma 6 applet";

  inputs.nixpkgs.url = "https://channels.nixos.org/nixos-unstable/nixexprs.tar.xz";

  outputs =
    { self, nixpkgs }:
    let
      inherit (nixpkgs) lib;

      systems = [
        "x86_64-linux"
        "aarch64-linux"
      ];

      overlay = import ./nix/overlay.nix { patchKickoff = true; };
      unpatchedOverlay = import ./nix/overlay.nix { patchKickoff = false; };

      pkgsWith =
        overlayToUse: system:
        import nixpkgs {
          inherit system;
          overlays = [ overlayToUse ];
        };

      forAllSystems =
        f:
        lib.genAttrs systems (
          system: f (pkgsWith overlay system) nixpkgs.legacyPackages.${system} (pkgsWith unpatchedOverlay system)
        );
    in
    {
      overlays.default = overlay;

      nixosModules.default = import ./nix/nixos-module.nix { inherit overlay; };

      homeManagerModules.default = import ./nix/home-module.nix { inherit overlay; };

      packages = forAllSystems (
        pkgs: _: _: {
          inherit (pkgs) modern-applications-menu modernappmenu-service modernappmenuctl;
          default = pkgs.runCommand "modern-applications-menu-all" { } ''
            mkdir -p $out
            cp -r --no-preserve=mode ${pkgs.modern-applications-menu}/. $out/
            cp -r --no-preserve=mode ${pkgs.modernappmenu-service}/. $out/
            cp -r --no-preserve=mode ${pkgs.modernappmenuctl}/. $out/
          '';
        }
      );

      devShells = forAllSystems (
        pkgs: stock: _: {
          default = stock.mkShell {
            inputsFrom = [
              pkgs.modern-applications-menu
              pkgs.modernappmenu-service
            ];
            packages = [
              stock.kdePackages.plasma-sdk
              stock.kdePackages.qtdeclarative
              stock.kdePackages.plasma-desktop
              stock.kdePackages.plasma-workspace
              stock.kdePackages.kded
              pkgs.modernappmenuctl
            ];
          };
        }
      );

      test = forAllSystems (
        pkgs: stock: light: {
          modern-applications-menu = pkgs.modern-applications-menu.overrideAttrs { doCheck = true; };
          modernappmenu-service = pkgs.modernappmenu-service.overrideAttrs { doCheck = true; };

          kickoff-patch = stock.runCommand "kickoff-patch" { } ''
            mkdir source
            tar -xf ${stock.kdePackages.plasma-desktop.src} -C source --strip-components=1 --wildcards '*/applets/kickoff/main.qml'
            cd source
            ${pkgs.kickoffPatch}
            touch $out
          '';

          vm = import ./nix/vm-test.nix {
            inherit pkgs;
            nixosModule = import ./nix/nixos-module.nix {
              inherit overlay;
              applyOverlay = false;
            };
          };

          vm-minimal = import ./nix/vm-test-minimal.nix {
            pkgs = light;
            nixosModule = import ./nix/nixos-module.nix {
              inherit overlay;
              applyOverlay = false;
            };
          };
        }
      );
    };
}
