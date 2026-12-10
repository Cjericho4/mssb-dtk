# GitHub Actions

## This repository

`.github/workflows/build.yml` builds `GYQE01` on every push and pull request.

- **Build container:** `ghcr.io/littlecoaks/littlecoaks-mssb-dtk-build:main`, built by a
  private `LittleCoaks/littlecoaks-mssb-dtk-build` repository made from
  `encounter/dtk-template-build` (see [Build Repository](#build-repository)).
  Its `orig/GYQE01` needs `sys/main.dol` and `files/aaaa.dat`; the workflow runs
  `decompress.py` to extract the RELs. The package must give this repository
  Read access under "Manage Actions access". If the pull still fails with
  `403 Forbidden`, add a classic personal access token with only the
  `read:packages` scope as the Actions secret `GHCR_TOKEN`; the workflow uses
  it in place of the job token when it is set.
- **Compile check on every pull request:** `compile.yml` runs on every PR,
  forks included, with no secrets and no game files.
  `tools/compile_check.py` writes a stand-in `config.json` listing every
  object in `configure.py`, so `configure.py` emits the normal compile rules
  without splitting the DOL, then compiles every C/C++ source with the public
  compilers. Headers the split extracts from the game (`extract:` in
  `config.yml`) become one-byte placeholders, and assembly sources are
  skipped. It checks that the code compiles, not that it matches. Run it
  locally in a clean checkout: `python tools/compile_check.py`.
- **Full builds of fork pull requests:** GitHub gives fork PR runs no secrets
  and a job token that cannot pull private packages, so `build.yml` skips
  them. `fork-pr.yml` builds them on `pull_request_target` instead, for the
  progress report. Each run waits in the `fork-pr` environment until a
  maintainer approves it under "Review deployments" on the run; leaving it
  unapproved is fine. Approved code runs next to the game files, so read the
  diff first, above all `configure.py` and `tools/`. Every new push needs a
  new approval. These runs use no build cache and publish no badges. The
  `fork-pr` environment must have required reviewers: if it is missing,
  GitHub creates it with no protection.
- **Progress badges and chart:** on pushes to `main`, `tools/progress_badges.py`
  turns `report.json` into shields.io endpoint files, and
  `tools/progress_history.py` adds the report to `history.json` and redraws
  `progress.svg` and `progress_dark.svg`. All of these are force-pushed to the
  `badges` branch, which holds one commit; `history.json` is read back from it
  on the next run. The first run starts from `tools/progress_history_seed.json`,
  which was made with `python tools/progress_history.py backfill`. The README's
  badges and chart read from the `badges` branch. decomp.dev and the
  `PROGRESS_API_KEY` upload described below are not used.

The rest of this page is the upstream template's general setup guide.

This repository includes [.github.example/workflows/build.yml](/.github.example/workflows/build.yml) as an example CI workflow. To use it for your project, follow the setup instructions below.

- [Build Repository](#build-repository)
- [Progress](#progress)
- [Workflow](#workflow)

## Build Repository

This repository will be used to build and store the CI build container.

> [!CAUTION]
> This repository should be **private** to avoid exposing the game's assets.

1. [Create a **private** repository from `encounter/dtk-template-build`](https://github.com/new?template_name=dtk-template-build&template_owner=encounter). A common name is your project's repository name with `-build` appended. For example, `tww-build`.

2. Once the repository is created, add your game's assets to the `orig/GAMEID` directory. (Replace `GAMEID` with your game's ID, matching the `orig` layout in your main repository.)  
    **Only include game files necessary for the build**, such as `sys/main.dol` and any `.rel` or `.sel` files.

3. Once the build container action completes, visit the package settings:  
    ![GitHub repository packages](images/github_build_repo_packages.png)  
    ![GitHub package settings](images/github_package_settings.png)

4. Under "Manage Actions access", add your project's main repository with the "Read" role:  
    ![GitHub package Actions access](images/github_package_settings_access.png)

## Progress

1. In the [GC/Wii Decompilation Discord](https://discord.gg/hKx3FJJgrV), visit `#frogress` and request an API key for your project.  
    Please provide the following:
    - Project name
    - Repository URL
    - Game ID(s)
    - Whether the game has RELs

2. On GitHub, visit your repo's `/settings/secrets/actions/new` and add a new secret with the name `PROGRESS_API_KEY`:  
    ![GitHub Actions secrets](images/github_actions_secrets.png)

## Workflow

1. Rename `.github.example` to `.github`.

2. In `build.yml`, update the `container:` to point to the new [build image](#build-repository).

3. In `build.yml`, replace `GAMEID` with your game's ID. (Or list of IDs, for multi-version support.)

4. In `build.yml`, update `PROGRESS_SLUG` to match the project name on [frogress](#progress).

5. Commit and push the changes to your repository.

If everything is set up correctly, the workflow will build all versions on every push or pull request, and upload progress on pushes the `main` branch.
