using std::Result;

public namespace miniaudio {

public func version() : std::string_view {
    return std::string_view(ffi::chem_ma_version_string())
}

public func error_string(code : int) : std::string_view {
    return std::string_view(ffi::chem_ma_result_description(code))
}

public func is_ok(code : int) : bool {
    return code == ResultCode.SUCCESS as int
}

public func decode_f32_from_memory(data : *u8, data_size : size_t, channels : uint = 0u, sample_rate : uint = 0u) : Result<DecodedAudio, int> {
    var raw = chem_ma_decoded_audio {
        samples : null,
        frame_count : 0u64,
        channels : 0u,
        sample_rate : 0u,
        format : 0u
    };
    var rc = ffi::chem_ma_decode_f32_memory(data as *void, data_size, channels, sample_rate, &mut raw);
    if(!is_ok(rc)) {
        return Result.Err(rc)
    }

    return Result.Ok(DecodedAudio.make(raw.samples, raw.frame_count, raw.channels, raw.sample_rate, raw.format as Format))
}

}
