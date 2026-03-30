public namespace miniaudio {

public struct DecodedAudio {
    public var samples : *mut float
    public var frame_count : u64
    public var channels : uint
    public var sample_rate : uint
    public var format : Format

    @constructor
    func make(samples : *mut float, frame_count : u64, channels : uint, sample_rate : uint, format : Format) {
        return DecodedAudio {
            samples : samples,
            frame_count : frame_count,
            channels : channels,
            sample_rate : sample_rate,
            format : format
        }
    }

    func sample_count(&self) : size_t {
        return (frame_count as size_t) * (channels as size_t)
    }

    func bytes_len(&self) : size_t {
        return sample_count() * sizeof(float)
    }

    @delete
    func delete(&mut self) {
        if(samples != null) {
            ffi::chem_ma_free(samples as *void)
            samples = null
        }
    }
}

}
