public namespace miniaudio {

protected struct chem_ma_decoded_audio {
    public var samples : *mut float
    public var frame_count : u64
    public var channels : uint
    public var sample_rate : uint
    public var format : uint
}

protected struct ffi {
    @extern
    func chem_ma_version_string() : *char;

    @extern
    func chem_ma_result_description(result : int) : *char;

    @extern
    func chem_ma_decode_f32_memory(data : *void, data_size : size_t, channels : uint, sample_rate : uint, out_audio : *mut chem_ma_decoded_audio) : int;

    @extern
    func chem_ma_free(ptr : *void) : void;
}

}
