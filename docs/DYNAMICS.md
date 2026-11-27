# GPView dynamics inputs

`gpview-dynamics` selects a numbered workflow and passes explicitly supplied parameters to the original calculation routines. No scientific parameter defaults are introduced.

```sh
gpview-dynamics --help
gpview-dynamics parameters.txt 1201
```

The parameter file uses one `key$ value` entry per line. Blank lines and lines starting with `#` are ignored. A trailing `#` comment is allowed after a value; double quotes enclose values containing spaces. For example, workflow 1201 requires:

```text
loginfile$ "calculation.log"
methodcho$ 1
```

This example shows the input syntax, not a scientific recommendation for `methodcho`. Choose each option using the established calculation setup. Numbered workflows can read and write additional fixed-name files in the current working directory, so run them in the intended calculation directory with the required inputs present.

Missing keys, duplicate keys, invalid numeric values, and malformed lines are rejected before a workflow is called. Input and output paths are used exactly as supplied; the dispatcher does not append a guessed filename suffix. The original dispatcher contained undeclared variables and inconsistent declarations; its input plumbing has been repaired while the calculation bodies are retained.

## Required keys by workflow

Each key below ends in `$` in the parameter file. Values retain the units and meanings expected by the original calculation routine.

| Workflow | Required keys |
| --- | --- |
| 1009 | `natoms$`, `lognewfile$` |
| 1010 | `natoms$`, `nstates$`, `loginfile$` |
| 1011 | `basischo$`, `thry$`, `node$`, `loginfile$`, `gjfoutfile$`, `rwfchkfile$`, `nstates$`, `charge$`, `multiplicity$`, `dt$` |
| 1012 | `logoldinfile$`, `lognewinfile$`, `dt$` |
| 1013 | `basischo$`, `thry$`, `node$`, `logoldinfile$`, `lognewinfile$`, `gjfoutfile$`, `rwfchkfile$`, `charge$`, `multiplicity$` |
| 1014 | `loginfile$` |
| 1100 | `loginfile$`, `dumpfile$` |
| 1101 | `loginfile$`, `dumpfile$` |
| 1102 | `loginfile$`, `dumpfile$` |
| 1103 | `loginfile$`, `dumpfile$` |
| 1104 | `basischo$`, `thry$`, `node$`, `loginfile$`, `freqoutfile$`, `gjfoutfile$`, `rwfchkfile$`, `maxtraj$`, `ttt$`, `nstates$`, `root$`, `charge$`, `multiplicity$`, `randcho$` |
| 1105 | `basischo$`, `thry$`, `node$`, `loginfile$`, `gjfoutfile$`, `rwfchkfile$`, `maxtraj$`, `nstates$`, `root$`, `charge$`, `multiplicity$`, `maxen$`, `minen$` |
| 1106 | `basischo$`, `thry$`, `node$`, `rrinfile$`, `gjfoutfile$`, `vvinfile$`, `rwfchkfile$`, `maxtraj$`, `nstates$`, `root$`, `charge$`, `multiplicity$` |
| 1111 | `loginfile$` |
| 1115 | `loginfile$`, `nsample$` |
| 1201 | `loginfile$`, `methodcho$` |
| 1203 | `loginfile$` |
| 1205 | `loginfile$`, `negstd$`, `casidacho$`, `xpycho$` |
| 1207 | `logoldfile$`, `lognewfile$`, `dt$`, `option$` |
| 1210 | `loginfile$`, `negstd$` |
| 1212 | `maxstep$` |
| 1214 | `loginfile$`, `negstd$`, `mcho$` |
| 1215 | `basischo$`, `thry$`, `node$`, `keyfile$`, `maxpath$`, `maxstep$`, `nstates$`, `root$`, `charge$`, `multiplicity$`, `negstd$`, `odecho$`, `eps_abs$`, `eps_rel$`, `dtau$`, `dthh$`, `dt$`, `ovlpcho$`, `trdncho$`, `nactcho$`, `rejsp$`, `rejkicoe$`, `casidacho$`, `xpycho$` |
| 1216 | `nstates$`, `nsteps$`, `minpath$`, `maxpath$` |
| 1220 | `logfile$`, `stepcho$`, `eps_abs$`, `eps_rel$`, `dt$`, `hh$`, `t_max$`, `maxstep$`, `rejsp$`, `rejkicoe$` |

## Compatibility aliases

The following existing input names are accepted. Supplying both an alias and its canonical key is a duplicate-key error.

| Alias | Canonical key |
| --- | --- |
| `basis$` | `basischo$` |
| `cpu$` | `node$` |
| `g09_log$` | `loginfile$` |
| `g09_gjf$` | `gjfoutfile$` |
| `g09_chk$` | `rwfchkfile$` |
| `n_atoms$` | `natoms$` |
| `n_ex_state$` | `nstates$` |
| `ini_root$` | `root$` |
| `md_dt$` | `dt$` |

The `ping/` tables are found through `GPVIEW_DYNAMICS_DATA_DIR`, the configured installation data directory, or the source directory. Historical machine presets are available for the original workflows; select or supply the intended machine configuration for a calculation.
