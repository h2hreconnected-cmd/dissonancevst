# Harmonic Engine — experimental foundation

Independent C++17 DSP header; not connected to the production signal chain.
Rational soft clipping with asymmetric positive/negative knees, analytic first-order ADAA, linked peak envelope, adaptive drive reduction, parameter smoothing and per-channel 5 Hz DC blocker. No allocation or locks in process. Configure on audio thread or while stopped; prepare before use.

Balance is a shape control, not a calibrated H2/H3 ratio. ADAA reduces aliasing but does not eliminate it. The time-varying curve uses current coefficients for both endpoints; modulation artifacts require measurement. ADAA introduces approximately half-sample phase delay in the wet path; dry/wet phase interaction and DC blocker response require QA. No host latency claim. No automatic loudness matching yet. No tube/tape emulation claim.

Standalone test: c++ -std=c++17 -O2 Tests/HarmonicEngineTests.cpp -o harmonic_tests && ./harmonic_tests
Pending: compile and run, FFT harmonic/alias tests, DC settling, modulation, dry/wet response, CPU, vocal listening. No CI or production integration in this stage.
