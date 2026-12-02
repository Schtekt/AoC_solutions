{
  description = "Advent of Code C++ dev shell";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-25.11";

  outputs = { nixpkgs, ... }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAll = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
    in {
      devShells = forAll (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [
            gcc
            cmake
            ninja
            gdb
            clang-tools # clangd, clang-format, clang-tidy
            curl
          ];
          # Nix's hardening flags (_FORTIFY_SOURCE) warn in -O0 debug builds.
          hardeningDisable = [ "fortify" ];
        };
      });
    };
}
