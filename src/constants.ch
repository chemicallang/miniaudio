public namespace miniaudio {

public enum ResultCode : int {
    SUCCESS = 0,
    ERROR = -1,
    INVALID_ARGS = -2,
    OUT_OF_MEMORY = -4,
    INVALID_DATA = -33,
    AT_END = -17,
    TOO_BIG = -11
}

public enum Format : int {
    UNKNOWN = 0,
    U8 = 1,
    S16 = 2,
    S24 = 3,
    S32 = 4,
    F32 = 5
}

public const VERSION_MAJOR = 0
public const VERSION_MINOR = 11
public const VERSION_REVISION = 25

}
