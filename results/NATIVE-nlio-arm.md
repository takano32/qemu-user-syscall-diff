## Volatile rows (native run 1 vs 2): 2

ioctl (2)

## distro: volatile rows (run 1 vs 2): 2

ioctl (2)

## master: volatile rows (run 1 vs 2): 2

ioctl (2)

## distro: 10778 comparable rows, 4018 differ

| class | kind | rows |
|---|---|---|
| OTHER | ok/err | 46 |
| OTHER | ok/ok | 2 |
| order | err/err | 3970 |

### Syscalls per class

- **OTHER**: ioctl (48)
- order: ioctl (3970)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| ioctl | ok/err | `0` | `-ENOTTY` | 36 | `FS_IOC_FSGETXATTR,REG,OK`; `FS_IOC_FSGETXATTR,DIR,OK` |
| ioctl | ok/err | `0+w:2288571f` | `-ENOTTY` | 2 | `TIOCGDEV,PTM,OK`; `TIOCGDEV,PTS,OK` |
| ioctl | ok/err | `0+w:bed5ca61` | `-ENOTTY` | 2 | `FS_IOC_GETFSLABEL,REG,OK`; `FS_IOC_GETFSLABEL,DIR,OK` |
| ioctl | ok/err | `0+w:ece95d40` | `-ENOTTY` | 4 | `FS_IOC_GETFSUUID,NULL_RW,OK`; `FS_IOC_GETFSUUID,PTM,OK` |
| ioctl | ok/err | `0+w:fcde5813` | `-ENOTTY` | 2 | `FS_IOC_GETFSUUID,REG,OK`; `FS_IOC_GETFSUUID,DIR,OK` |
| ioctl | ok/ok | `0+w:1de8dba7` | `0+w:baa8da33` | 2 | `TCGETA,PTM,OK`; `TCGETA,PTS,OK` |

## master: 10778 comparable rows, 3934 differ

| class | kind | rows |
|---|---|---|
| OTHER | ok/err | 46 |
| OTHER | ok/ok | 2 |
| order | err/err | 3886 |

### Syscalls per class

- **OTHER**: ioctl (48)
- order: ioctl (3886)

### Rows not yet triaged (class OTHER)

| syscall | kind | native | qemu | rows | first rows |
|---|---|---|---|---|---|
| ioctl | ok/err | `0` | `-ENOTTY` | 36 | `FS_IOC_FSGETXATTR,REG,OK`; `FS_IOC_FSGETXATTR,DIR,OK` |
| ioctl | ok/err | `0+w:2288571f` | `-ENOTTY` | 2 | `TIOCGDEV,PTM,OK`; `TIOCGDEV,PTS,OK` |
| ioctl | ok/err | `0+w:bed5ca61` | `-ENOTTY` | 2 | `FS_IOC_GETFSLABEL,REG,OK`; `FS_IOC_GETFSLABEL,DIR,OK` |
| ioctl | ok/err | `0+w:ece95d40` | `-ENOTTY` | 4 | `FS_IOC_GETFSUUID,NULL_RW,OK`; `FS_IOC_GETFSUUID,PTM,OK` |
| ioctl | ok/err | `0+w:fcde5813` | `-ENOTTY` | 2 | `FS_IOC_GETFSUUID,REG,OK`; `FS_IOC_GETFSUUID,DIR,OK` |
| ioctl | ok/ok | `0+w:1de8dba7` | `0+w:baa8da33` | 2 | `TCGETA,PTM,OK`; `TCGETA,PTS,OK` |

