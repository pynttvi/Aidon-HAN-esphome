#include "han_parser.h"
#include "esphome/core/log.h"
#include <cctype>
#include <cstdlib>

namespace esphome
{
  namespace han_parser
  {

    static const char *const TAG = "han_parser";

    bool HANParser::extract_(const std::string &s, const char *key, std::string &out)
    {
      size_t p = s.find(key);
      if (p == std::string::npos)
        return false;
      p = s.find('(', p);
      if (p == std::string::npos)
        return false;
      size_t q = s.find(')', p + 1);
      if (q == std::string::npos)
        return false;
      out.assign(s.begin() + p + 1, s.begin() + q);
      return true;
    }

    float HANParser::to_num_(std::string v)
    {
      size_t star = v.find('*');
      if (star != std::string::npos)
        v.erase(star);
      for (char &c : v)
        if (c == ',')
          c = '.';
      return static_cast<float>(atof(v.c_str()));
    }

    void HANParser::process_ascii_frame_()
    {
      // Build ASCII from the collected frame
      std::string ascii;
      ascii.reserve(buf_.size());
      for (auto b : buf_)
        if (isprint(b) || b == '\r' || b == '\n')
          ascii += (char)b;

      std::string v;

      // ---- Energies (kWh)
      if (imp_kwh_ && extract_(ascii, "1-0:1.8.0", v))
        imp_kwh_->publish_state(to_num_(v));
      if (exp_kwh_ && extract_(ascii, "1-0:2.8.0", v))
        exp_kwh_->publish_state(to_num_(v));

      // ---- Instantaneous power (kW OBIS), convert to W
      float import_kw = 0.0f;
      float export_kw = 0.0f;
      bool have_import_kw = false;
      bool have_export_kw = false;

      if (extract_(ascii, "1-0:1.7.0", v))
      {
        import_kw = to_num_(v);
        have_import_kw = true;
      }
      if (extract_(ascii, "1-0:2.7.0", v))
      {
        export_kw = to_num_(v);
        have_export_kw = true;
      }

      if (power_w_ && have_import_kw)
      {
        // Keep "Power" as import-only
        power_w_->publish_state(import_kw * 1000.0f);
      }

      // ---- Net power (import - export), in W
      if (net_power_w_)
      {
        bool published = false;

        if (have_import_kw || have_export_kw)
        {
          float imp = have_import_kw ? import_kw : 0.0f;
          float exp = have_export_kw ? export_kw : 0.0f;
          net_power_w_->publish_state((imp - exp) * 1000.0f);
          published = true;
        }

        if (!published)
        {
          // Fallback: sum per-phase import/export (kW) if present
          const char *imp_keys[3] = {"1-0:21.7.0", "1-0:41.7.0", "1-0:61.7.0"};
          const char *exp_keys[3] = {"1-0:22.7.0", "1-0:42.7.0", "1-0:62.7.0"};
          float imp_sum = 0.0f, exp_sum = 0.0f;
          bool have_imp = false, have_exp = false;

          for (auto *k : imp_keys)
          {
            if (extract_(ascii, k, v))
            {
              imp_sum += to_num_(v);
              have_imp = true;
            }
          }
          for (auto *k : exp_keys)
          {
            if (extract_(ascii, k, v))
            {
              exp_sum += to_num_(v);
              have_exp = true;
            }
          }

          if (have_imp || have_exp)
          {
            net_power_w_->publish_state((imp_sum - exp_sum) * 1000.0f);
          }
        }
      }

      // ---- Voltages (V)
      if (v_l1_ && extract_(ascii, "1-0:32.7.0", v))
        v_l1_->publish_state(to_num_(v));
      if (v_l2_ && extract_(ascii, "1-0:52.7.0", v))
        v_l2_->publish_state(to_num_(v));
      if (v_l3_ && extract_(ascii, "1-0:72.7.0", v))
        v_l3_->publish_state(to_num_(v));

      // ---- Currents (A) (can be negative when exporting)
      if (i_l1_ && extract_(ascii, "1-0:31.7.0", v))
        i_l1_->publish_state(to_num_(v));
      if (i_l2_ && extract_(ascii, "1-0:51.7.0", v))
        i_l2_->publish_state(to_num_(v));
      if (i_l3_ && extract_(ascii, "1-0:71.7.0", v))
        i_l3_->publish_state(to_num_(v));
    }

    void HANParser::loop()
    {
      while (this->available())
      {
        int b = this->read();
        if (b < 0)
          continue;

        if (!in_ascii_)
        {
          if (b == 0x2F)
          { // '/'
            in_ascii_ = true;
            buf_.clear();
            buf_.push_back((uint8_t)b);
          }
          continue;
        }

        buf_.push_back((uint8_t)b);

        if (b == 0x21)
        { // '!' (end of EFS2)
          process_ascii_frame_();
          buf_.clear();
          in_ascii_ = false;
        }

        if (buf_.size() > 2048)
        { // safety
          buf_.clear();
          in_ascii_ = false;
        }
      }
    }

  } // namespace han_parser
} // namespace esphome
