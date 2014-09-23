#ifndef USB_DEVICE_H_
#define USB_DEVICE_H_

#include <stdexcept>
#include <string>
#include <boost/function.hpp>
#include <boost/thread.hpp>

#include <libusb-1.0/libusb.h>

namespace lusb
{

struct UsbDeviceException : public std::runtime_error
{
  libusb_error error_code;
  UsbDeviceException(int code, const char* msg) :
      std::runtime_error(msg), error_code((libusb_error)code)
  {
  }
};

class UsbDevice
{
public:
  UsbDevice(unsigned short vid, unsigned short pid, unsigned char mi);
  UsbDevice(unsigned short vid, unsigned short pid);
  UsbDevice();
  ~UsbDevice();

  void setDevceIds(unsigned short vid, unsigned short pid, unsigned char mi);
  bool open();
  void close();

  bool isOpen() const;

  bool bulkWrite(const void * data, int size, unsigned char endpoint, int timeout);
  int bulkRead(void * data, int size, unsigned char endpoint, int timeout);
  bool interruptWrite(const void * data, int size, unsigned char endpoint, int timeout);
  int interruptRead(void * data, int size, unsigned char endpoint, int timeout);

  typedef boost::function<void(const void *data, int size)> Callback;
  void startBulkReadThread(Callback callback, unsigned char endpoint);
  void stopBulkReadThread(unsigned char endpoint);
  void startinterruptReadThread(Callback callback, unsigned char endpoint);
  void stopInterruptReadThread(unsigned char endpoint);

  bool throw_errors_;
  libusb_error getLastError(std::string &str) const;
  void setDebugLevel(unsigned char level);

private:
  bool handleError(int err);
  void throwError(int err);
  void init();
  void closeDevice();

  void bulkReadThread(Callback callback, unsigned char endpoint);
  void interruptReadThread(Callback callback, unsigned char endpoint);

  libusb_error error_code_;
  std::string error_str_;

  unsigned short vid_;
  unsigned short pid_;
  unsigned char mi_;
  bool open_;
  libusb_device_handle *libusb_handle_;
  libusb_context *ctx_;
  boost::thread bulk_threads_[128];
  bool bulk_threads_enable_[128];
  boost::thread interrupt_threads_[128];
  bool interrupt_threads_enable_[128];

};
} //namespace lusb

#endif /* USB_DEVICE_H_ */
