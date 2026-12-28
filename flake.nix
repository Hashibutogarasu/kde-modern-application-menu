{
  description = "Modern Applications Menu - a KDE Plasma 6 applet";

  inputs.nixpkgs.url = "https://channels.nixos.org/nixos-unstable/nixexprs.tar.xz";

  outputs =
    { self, nixpkgs }:
    let
      systems = [
        "x86_64-linux"
        "aarch64-linux"
      ];
      forAllSystems = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in
    {
      packages = forAllSystems (pkgs: rec {
        modern-applications-menu = pkgs.callPackage ./nix/package.nix { };
        default = modern-applications-menu;
      });

      overlays.default = final: _prev: {
        modern-applications-menu = final.callPackage ./nix/package.nix { };
      };

      # Enable with: imports = [ inputs.<name>.homeManagerModules.default ];
      #              programs.modern-applications-menu.enable = true;
      homeManagerModules.default =
        {
          config,
          lib,
          pkgs,
          ...
        }:
        {
          options.programs.modern-applications-menu.enable = lib.mkEnableOption "Modern Applications Menu Plasma applet";

          config = lib.mkIf config.programs.modern-applications-menu.enable {
            home.packages = [ self.packages.${pkgs.stdenv.hostPlatform.system}.default ];
          };
        };

      devShells = forAllSystems (pkgs: {
        default = pkgs.mkShell {
          inputsFrom = [ self.packages.${pkgs.stdenv.hostPlatform.system}.default ];
          packages = [
            pkgs.kdePackages.plasma-sdk
            pkgs.kdePackages.qtdeclarative
          ];
          shellHook = ''
            export QT_PLUGIN_PATH="$PWD/build/bin:$QT_PLUGIN_PATH"
          '';
        };
      });

      checks = forAllSystems (pkgs: {
        build = self.packages.${pkgs.stdenv.hostPlatform.system}.default;
      });
    };
}
